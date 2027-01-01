// Same random orders through both books: results must match, then compare time.
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
#include "map_book.hpp"

template <class Book> long run(const char* name) {
    const int N = 1000000;
    Book b; std::mt19937 rng(1); long sum = 0;
    std::vector<long long> ns; ns.reserve(N);
    for (int i = 1; i <= N; i++) {
        bool buy = rng() % 2 == 0;
        int price = 95 + rng() % 11, qty = 1 + rng() % 10, old = 1 + rng() % i;
        auto t0 = std::chrono::steady_clock::now();
        sum += b.add({i, buy, price, qty});
        auto t1 = std::chrono::steady_clock::now();
        ns.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());
        if (i % 4 == 0) sum += b.cancel(old);
    }
    std::sort(ns.begin(), ns.end());
    std::cout << name << ": p50 " << ns[N / 2] << " ns, p99 " << ns[N * 99 / 100] << " ns\n";
    return sum;
}

int main() {
    long a = run<MapBook>("map book  "), b = run<OrderBook>("fixed book");
    std::cout << (a == b ? "Results match\n" : "MISMATCH\n");
    return a != b;
}
