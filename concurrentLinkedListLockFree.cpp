// ConcurrentLinkedListLockFree.cpp
// Lock-free (Harris 2001) sorted linked list, with 100 000 total operations
// Usage: ./list_lockfree <num_threads>

#include <atomic>
#include <thread>
#include <vector>
#include <random>
#include <chrono>
#include <iostream>
#include <limits>
#include <cstdint>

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
            delete node;  // someone else inserted
        }
    }

    bool remove(int x) {
        while (true) {
            Node* pred; Node* curr;
            if (!find(x, &pred, &curr) || curr->key != x)
                return false;
            Node* succ = curr->next.load();
            // logically mark
            if (!isMarked(succ)) {
                if (curr->next.compare_exchange_strong(succ, getMarked(succ))) {
                    // physical removal
                    pred->next.compare_exchange_strong(curr, succ);
                    return true;
                }
            }
        }
    }

private:
    Node* head;

    // Harris “find” that returns predecessor & current
    bool find(int x, Node** left, Node** right) {
        retry:
        Node* pred = head;
        Node* curr = head->next.load(std::memory_order_acquire);
        while (true) {
            Node* succ = curr->next.load(std::memory_order_acquire);
            // skip marked nodes
            while (isMarked(succ)) {
                if (!pred->next.compare_exchange_strong(curr, getUnmarked(succ)))
                    goto retry;
                curr = getUnmarked(succ);
                succ = curr->next.load(std::memory_order_acquire);
            }
            if (curr->key >= x) {
                *left  = pred;
                *right = curr;
                return true;
            }
            pred = curr;
            curr = succ;
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <num_threads>\n";
        return 1;
    }
    const int numThreads = std::stoi(argv[1]);
    const int totalOps   = 100000;
    LockFreeList list;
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
    std::cout << "\nElapsed (lock-free): " << elapsed.count() << "s\n";
    return 0;
}
