#include "list_impl.hpp"
#include <string>
#include <iostream>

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
