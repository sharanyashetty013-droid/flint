// C++ copy of the hardware logic. Writes random ticks and the expected orders.
#include <algorithm>
#include <fstream>
#include <random>
#include "../src/flint.hpp"

int main() {
    std::ofstream ticks("ticks.txt"), exp("expected.txt");
    std::mt19937 rng(7); RiskGate risk;
    int bp = 0, bq = 0, ap = 0, aq = 0, pos = 0, bage = 0, aage = 0;
    const int N = 100000;
    for (int i = 0; i < N; i++) {
        int kill = i == N - 1000, ask = rng() % 2;
        int price = 95 + rng() % 12, qty = rng() % 10;
        ticks << kill << ' ' << ask << ' ' << price << ' ' << qty << '\n';
        if (kill) risk.killed = true;
        if (ask) { ap = price; aq = qty; aage = 0; bage++; }
        else     { bp = price; bq = qty; bage = 0; aage++; }
        bool buy = aq && ap <= 99 && aage <= 8;        // stale check
        bool sell = !buy && pos > 0 && bq && bp >= 103 && bage <= 8;
        if (!buy && !sell) continue;
        int size = buy ? std::min(5, aq) : std::min({5, bq, pos});
        if (!risk.allow(buy, size, pos)) continue;
        pos += buy ? size : -size;
        exp << buy << ' ' << size << ' ' << (buy ? ap : bp) << '\n';
    }
}
