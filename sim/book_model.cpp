// C++ copy of hdl/book.v: writes random orders and the expected results.
#include <algorithm>
#include <fstream>
#include <random>
int main() {
    std::ofstream in("book_in.txt"), exp("book_exp.txt");
    std::mt19937 rng(3); int lv[2][256] = {};
    for (int n = 0; n < 20000; n++) {
        int cancel = rng() % 5 == 0, buy = rng() % 2, price = 90 + rng() % 21, qty = rng() % 50, ioc = rng() % 4 == 0;
        in << cancel << ' ' << buy << ' ' << price << ' ' << qty << ' ' << ioc << '\n';
        int traded = 0;
        if (cancel) lv[buy][price] = std::max(0, lv[buy][price] - qty);
        else {
            for (int k = 1; k <= 255 && qty; k++) {
                int p = buy ? k : 256 - k;
                if (buy ? p > price : p < price) break;
                int t = std::min(qty, lv[!buy][p]);
                lv[!buy][p] -= t; qty -= t; traded += t;
            }
            if (!ioc) lv[buy][price] += qty;
        }
        int bid = 0, ask = 0;
        for (int p = 255; p; p--) { if (!bid && lv[1][p]) bid = p; if (lv[0][p]) ask = p; }
        exp << traded << ' ' << bid << ' ' << ask << '\n';
    }
}
