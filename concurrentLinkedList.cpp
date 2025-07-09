#include "list_impl.hpp"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void print_usage(const char* prog) {
    std::cerr << "Usage:\n"
              << "  " << prog << " <mutex|lockfree> <threads>\n"
              << "  " << prog << " --max_threads <N>\n";
}

int main(int argc, char* argv[]) {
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
