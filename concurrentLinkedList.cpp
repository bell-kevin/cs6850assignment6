#include <atomic>
#include <chrono>
#include <cstdint>
#include <forward_list>
#include <mutex>
#include <iostream>
#include <limits>
#include <random>
#include <shared_mutex>
#include <thread>
#include <vector>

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
void run_list(const char* label, int numThreads) {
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
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <mutex|lockfree> <num_threads>\n";
        return 1;
    }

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

