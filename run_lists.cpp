// Utility program to benchmark linked list implementations (AGPLv3)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "list_impl.hpp"

int main(int argc, char* argv[]) {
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
    thread_counts.erase(std::remove_if(thread_counts.begin(), thread_counts.end(), [max_threads](int t){ return t > max_threads; }),
                        thread_counts.end());

    std::vector<std::pair<int, double>> mutex_times;
    for (int t : thread_counts) {
        std::cout << "Running list mutex with " << t << " threads" << std::endl;
        double sec = run_list<SortedList>("mutex", t);
        mutex_times.push_back({t, sec});
    }

    std::vector<std::pair<int, double>> lockfree_times;
    for (int t : thread_counts) {
        std::cout << "Running list lockfree with " << t << " threads" << std::endl;
        double sec = run_list<LockFreeList>("lock-free", t);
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

