// Utility program to benchmark linked list implementations (AGPLv3)
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <regex>
#include <string>
#include <limits>
#include <vector>
#include <algorithm>

void compile_programs() {
    const char* cmd = "g++ -std=c++17 -O2 concurrentLinkedList.cpp -o list";
    int ret = std::system(cmd);
    if (ret != 0) {
        std::cerr << "Compilation failed" << std::endl;
        std::exit(1);
    }
}

double run_program(const std::string& mode, int threads) {
    std::string cmd = "./list " + mode + " " + std::to_string(threads);
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        std::cerr << "Failed to run " << cmd << std::endl;
        return std::numeric_limits<double>::quiet_NaN();
    }
    std::string output;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe)) {
        std::cout << buffer;
        output += buffer;
    }
    pclose(pipe);
    std::regex re("Elapsed.*: ([0-9.]+)s");
    std::smatch m;
    if (std::regex_search(output, m, re)) {
        return std::stod(m[1]);
    }
    return std::numeric_limits<double>::quiet_NaN();
}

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

    compile_programs();

    std::vector<int> thread_counts{1, 2, 4, 8, 16, 32, 64};
    thread_counts.erase(std::remove_if(thread_counts.begin(), thread_counts.end(), [max_threads](int t){ return t > max_threads; }),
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

