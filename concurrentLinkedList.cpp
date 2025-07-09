#include "list_impl.hpp"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
#include <limits>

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
