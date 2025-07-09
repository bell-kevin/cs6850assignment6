#!/usr/bin/env python3
# Utility script to benchmark linked list implementations (AGPLv3)

import subprocess
import re
import argparse


def compile_programs():
    subprocess.run(["g++", "-std=c++17", "-O2", "concurrentLinkedListMutex.cpp", "-o", "list_mutex"], check=True)
    subprocess.run(["g++", "-std=c++17", "-O2", "concurrentLinkedListLockFree.cpp", "-o", "list_lockfree"], check=True)


def run_program(prog: str, threads: int) -> float:
    result = subprocess.run([f"./{prog}", str(threads)], capture_output=True, text=True)
    print(result.stdout, end="")
    match = re.search(r"Elapsed.*: ([0-9.]+)s", result.stdout)
    return float(match.group(1)) if match else float('nan')


def main():
    parser = argparse.ArgumentParser(description="Run linked list benchmarks")
    parser.add_argument("--max_threads", type=int, default=64,
                        help="maximum number of threads to test")
    args = parser.parse_args()

    compile_programs()

    # Only benchmark the specified powers of two up to max_threads
    thread_counts = [1, 2, 4, 8, 16, 32, 64]
    thread_counts = [t for t in thread_counts if t <= args.max_threads]

    mutex_times = []
    for i in thread_counts:
        print(f"Running list_mutex with {i} threads")
        t = run_program("list_mutex", i)
        mutex_times.append((i, t))

    lockfree_times = []
    for i in thread_counts:
        print(f"Running list_lockfree with {i} threads")
        t = run_program("list_lockfree", i)
        lockfree_times.append((i, t))

    print("\nSummary (threads : seconds):")
    print("Mutex:")
    for threads, sec in mutex_times:
        print(f"{threads}: {sec:.6f}")
    print("Lock-free:")
    for threads, sec in lockfree_times:
        print(f"{threads}: {sec:.6f}")


if __name__ == "__main__":
    main()
