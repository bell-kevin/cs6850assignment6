// concurrentLinkedList.cpp
// Provides two list implementations (mutex-based and lock-free)
// Use command-line options to choose which to run:
//   ./list mutex <threads>    - run with locks
//   ./list lockfree <threads> - run lock-free
//   ./list --max_threads N    - benchmark both across up to N threads

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <regex>
#include <string>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <forward_list>
#include <mutex>
#include <random>
#include <shared_mutex>
#include <thread>
#include <vector>
#include <limits>

// -------------------- Shared-mutex list --------------------
class SortedList {
public:
    using Iterator = std::forward_list<int>::iterator;

    void insert(int x) {
        std::unique_lock lock(mutex_);
        auto it = list_.begin();
        while (it != list_.end() && *it < x) ++it;
        if (it == list_.end() || *it != x)
            list_.insert_after(prev(it), x);
    }

    void remove(int x) {
        std::unique_lock lock(mutex_);
        auto prev_it = list_.begin();
        auto it = list_.begin();
        ++it; // skip dummy head
        while (it != list_.end() && *it != x) {
            ++prev_it;
            ++it;
        }
        if (it != list_.end() && *it == x)
            list_.erase_after(prev_it);
    }

    bool contains(int x) const {
        std::shared_lock lock(mutex_);
        for (int v : list_) {
            if (v == x) return true;
            if (v > x)  return false;
        }
        return false;
    }

private:
    Iterator prev(Iterator it) {
        auto p = list_.before_begin();
        for (; std::next(p) != it; ++p) {}
        return p;
    }

    mutable std::shared_mutex mutex_;
    std::forward_list<int> list_{std::numeric_limits<int>::min(),
                                std::numeric_limits<int>::max()};
};

// -------------------- Lock-free list --------------------
struct Node {
    int key;
    std::atomic<Node*> next;
    Node(int k) : key(k), next(nullptr) {}
};

inline Node* getMarked(Node* p) {
    return reinterpret_cast<Node*>(reinterpret_cast<uintptr_t>(p) | 1);
}
inline Node* getUnmarked(Node* p) {
    return reinterpret_cast<Node*>(reinterpret_cast<uintptr_t>(p) & ~uintptr_t(1));
}
inline bool isMarked(Node* p) {
    return (reinterpret_cast<uintptr_t>(p) & 1) != 0;
}

class LockFreeList {
public:
    LockFreeList() {
        head = new Node(std::numeric_limits<int>::min());
        Node* tail = new Node(std::numeric_limits<int>::max());
        head->next.store(tail, std::memory_order_relaxed);
    }

    ~LockFreeList() {
        Node* curr = head;
        while (curr) {
            Node* next = getUnmarked(curr->next.load());
            delete curr;
            curr = next;
        }
    }

    bool contains(int x) {
        Node* curr = head;
        while (curr->key < x) {
            curr = getUnmarked(curr->next.load(std::memory_order_acquire));
        }
        return (curr->key == x && !isMarked(curr->next.load()));
    }

    bool insert(int x) {
        while (true) {
            Node* pred; Node* curr;
            if (find(x, &pred, &curr) && curr->key == x)
                return false;
            Node* node = new Node(x);
            node->next.store(curr, std::memory_order_relaxed);
            if (pred->next.compare_exchange_strong(curr, node))
                return true;
            delete node;
        }
    }

    bool remove(int x) {
        while (true) {
            Node* pred; Node* curr;
            if (!find(x, &pred, &curr) || curr->key != x)
                return false;
            Node* succ = curr->next.load();
            if (!isMarked(succ)) {
                if (curr->next.compare_exchange_strong(succ, getMarked(succ))) {
                    pred->next.compare_exchange_strong(curr, succ);
                    return true;
                }
            }
        }
    }

private:
    Node* head;

    bool find(int x, Node** left, Node** right) {
    retry:
        Node* pred = head;
        Node* curr = head->next.load(std::memory_order_acquire);
        while (true) {
            Node* succ = curr->next.load(std::memory_order_acquire);
            while (isMarked(succ)) {
                if (!pred->next.compare_exchange_strong(curr, getUnmarked(succ)))
                    goto retry;
                curr = getUnmarked(succ);
                succ = curr->next.load(std::memory_order_acquire);
            }
            if (curr->key >= x) {
                *left = pred;
                *right = curr;
                return true;
            }
            pred = curr;
            curr = succ;
        }
    }
};

// -------------------- Common test harness --------------------
template <typename List>
double run_list(const char* label, int numThreads) {
    constexpr int totalOps = 100000;
    List list;
    std::atomic<int> progress{0};

    auto worker = [&](int tid) {
        std::mt19937_64 rng(std::random_device{}() ^ tid);
        std::uniform_int_distribution<int> valDist(0, 99);
        std::uniform_int_distribution<int> opDist(1, 100);
        for (int i = tid; i < totalOps; i += numThreads) {
            int v = valDist(rng);
            int op = opDist(rng);
            if (op <= 10)         list.insert(v);
            else if (op <= 20)    list.remove(v);
            else                  list.contains(v);
            if (++progress % (totalOps/100) == 0) {
                std::cout << '.' << std::flush;
            }
        }
    };

    auto t_start = std::chrono::high_resolution_clock::now();
    std::vector<std::thread> threads;
    threads.reserve(numThreads);
    for (int i = 0; i < numThreads; ++i)
        threads.emplace_back(worker, i);
    for (auto& t : threads) t.join();
    auto t_end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = t_end - t_start;
    std::cout << "\nElapsed (" << label << "): " << elapsed.count() << "s\n";
    return elapsed.count();
}

void print_usage(const char* prog) {
    std::cerr << "Usage:\n"
              << "  " << prog << " <mutex|lockfree> <threads>\n"
              << "  " << prog << " --max_threads <N>\n";
}

// ---------------- Driver code from run_lists.cpp ----------------
// helper that runs the external `list` binary and returns the elapsed time
double run_program(const std::string& mode, int threads) {
    std::string cmd = "./list " + mode + " " + std::to_string(threads) + " 2>&1";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        std::cerr << "Failed to run: " << cmd << std::endl;
        return std::numeric_limits<double>::quiet_NaN();
    }
    std::string output;
    char buf[256];
    while (fgets(buf, sizeof(buf), pipe)) {
        std::cout << buf;
        output += buf;
    }
    pclose(pipe);
    std::regex r("Elapsed.*: ([0-9.]+)s");
    std::smatch m;
    if (std::regex_search(output, m, r)) {
        return std::stod(m[1]);
    }
    return std::numeric_limits<double>::quiet_NaN();
}

// function version of run_lists.cpp's main to allow calling from this file
int run_lists_driver(int argc, char* argv[]) {
    int max_threads = 64;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--max_threads" && i + 1 < argc) {
            max_threads = std::stoi(argv[++i]);
        } else {
            std::cerr << "Usage: " << argv[0] << " [--max_threads N]" << std::endl;
            return 1;
        }
    }

    std::vector<int> thread_counts{1, 2, 4, 8, 16, 32, 64};
    thread_counts.erase(std::remove_if(thread_counts.begin(), thread_counts.end(),
                                       [max_threads](int t){ return t > max_threads; }),
                        thread_counts.end());

    std::vector<std::pair<int, double>> mutex_times;
    for (int t : thread_counts) {
        std::cout << "Running list mutex with " << t << " threads" << std::endl;
        double sec = run_program("mutex", t);
        mutex_times.push_back({t, sec});
    }

    std::vector<std::pair<int, double>> lockfree_times;
    for (int t : thread_counts) {
        std::cout << "Running list lockfree with " << t << " threads" << std::endl;
        double sec = run_program("lockfree", t);
        lockfree_times.push_back({t, sec});
    }

    std::cout << "\nSummary (threads : seconds):" << std::endl;
    std::cout << "Mutex:" << std::endl;
    for (const auto& p : mutex_times) {
        std::cout << p.first << ": " << p.second << std::endl;
    }
    std::cout << "Lock-free:" << std::endl;
    for (const auto& p : lockfree_times) {
        std::cout << p.first << ": " << p.second << std::endl;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc >= 2 && std::string(argv[1]) == "--driver") {
        // pass remaining arguments to the driver version of run_lists
        return run_lists_driver(argc - 1, argv + 1);
    }
    if (argc == 3 && std::string(argv[1]) == "--max_threads") {
        int max_threads = std::stoi(argv[2]);
        std::vector<int> thread_counts{1, 2, 4, 8, 16, 32, 64};
        thread_counts.erase(std::remove_if(thread_counts.begin(), thread_counts.end(),
                                           [max_threads](int t){ return t > max_threads; }),
                            thread_counts.end());

        std::vector<std::pair<int,double>> mutex_times;
        for (int t : thread_counts) {
            std::cout << "Running mutex with " << t << " threads" << std::endl;
            double s = run_list<SortedList>("mutex", t);
            mutex_times.push_back({t, s});
        }

        std::vector<std::pair<int,double>> lockfree_times;
        for (int t : thread_counts) {
            std::cout << "Running lockfree with " << t << " threads" << std::endl;
            double s = run_list<LockFreeList>("lock-free", t);
            lockfree_times.push_back({t, s});
        }

        std::cout << "\nSummary (threads : seconds):" << std::endl;
        std::cout << "Mutex:" << std::endl;
        for (const auto& p : mutex_times) {
            std::cout << p.first << ": " << p.second << std::endl;
        }
        std::cout << "Lock-free:" << std::endl;
        for (const auto& p : lockfree_times) {
            std::cout << p.first << ": " << p.second << std::endl;
        }
        return 0;
    }

    if (argc == 3) {
        std::string mode = argv[1];
        int num = std::stoi(argv[2]);
        if (mode == "mutex") {
            run_list<SortedList>("mutex", num);
        } else if (mode == "lockfree") {
            run_list<LockFreeList>("lock-free", num);
        } else {
            std::cerr << "Unknown mode: " << mode << "\n";
            return 1;
        }
        return 0;
    }

    print_usage(argv[0]);
    return 1;
}
