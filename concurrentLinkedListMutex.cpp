// ConcurrentLinkedListMutex.cpp
// Blocking (shared_mutex) sorted linked list, with 100 000 total operations
// Usage: ./list_mutex <num_threads>

#include <forward_list>
#include <shared_mutex>
#include <thread>
#include <vector>
#include <random>
#include <chrono>
#include <iostream>
#include <atomic>
#include <mutex>
#include <limits>

class SortedList {
public:
    // iterator type alias for readability
    using Iterator = std::forward_list<int>::iterator;

    void insert(int x) {
        std::unique_lock lock(mutex_);
        auto it = std::begin(list_);
        // find insertion point
        while (it != list_.end() && *it < x) ++it;
        if (it == list_.end() || *it != x)
            list_.insert_after(prev(it), x);
    }

    void remove(int x) {
        std::unique_lock lock(mutex_);
        auto prev_it = std::begin(list_);
        auto it = std::begin(list_);
        // head is a dummy zero; real data starts after head
        ++it;
        while (it != list_.end() && *it != x) {
            ++prev_it;
            ++it;
        }
        if (it != list_.end() && *it == x)
            list_.erase_after(prev_it);
    }

    bool contains(int x) const {
        std::shared_lock lock(mutex_);
        for (auto v : list_) {
            if (v == x) return true;
            if (v > x)   return false;
        }
        return false;
    }

private:
    // helper to get iterator to element before `it`
    Iterator prev(Iterator it);

    mutable std::shared_mutex mutex_;
    std::forward_list<int> list_ = { std::numeric_limits<int>::min(), std::numeric_limits<int>::max() };
};

// definition of helper that finds the iterator preceding `it`
inline SortedList::Iterator SortedList::prev(Iterator it) {
    auto p = list_.before_begin();
    for (; std::next(p) != it; ++p) {}
    return p;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <num_threads>\n";
        return 1;
    }
    const int numThreads = std::stoi(argv[1]);
    const int totalOps   = 100000;
    SortedList list;
    std::atomic<int> progress{0};

    auto worker = [&](int tid) {
        std::mt19937_64 rng(std::random_device{}() ^ tid);
        std::uniform_int_distribution<int> valDist(0, 99);
        std::uniform_int_distribution<int> opDist(1, 100);
        // distribute totalOps evenly by round-robin
        for (int i = tid; i < totalOps; i += numThreads) {
            int v = valDist(rng);
            int op = opDist(rng);
            if (op <= 10)         list.insert(v);
            else if (op <= 20)    list.remove(v);
            else                  list.contains(v);
            // progress indicator at every 1%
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
    std::cout << "\nElapsed (mutex): " << elapsed.count() << "s\n";
    return 0;
}
