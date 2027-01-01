// Browser build of the Flint engine: the same OrderBook and RiskGate as src/.
#include "../src/flint.hpp"
#define API(n) extern "C" __attribute__((export_name(#n)))
static OrderBook* book;
static RiskGate risk;
static int pos, cash, size[256];
// A simulated market maker: 4 price levels on each side of mid.
API(quote) void quote(int mid) {
    if (!book) book = new OrderBook();
    for (int id = 0; id < 8; id++) book->cancel(id);
    for (int& s : size) s = 0;
    for (int k = 1; k <= 4; k++)
        for (int buy = 0; buy < 2; buy++) {
            int p = buy ? mid - k : mid + k, q = 20 + (mid * 7 + (buy ? k : -k) * 13 + 600) % 60;
            if (p < 1 || p > 255) continue;
            book->add({(k - 1) * 2 + buy, buy != 0, p, q});
            size[p] = q;
        }
}
// Returns the fill price, -1 if trading is stopped, -2 if over the limit, 0 if no fill.
API(order) int order(int buy, int qty) {
    if (risk.killed) return -1;
    if (!risk.allow(buy, qty, pos)) return -2;
    int px = buy ? book->bestAsk() : book->bestBid();
    int t = px ? book->add({100, buy != 0, px, qty}, false) : 0;
    if (!t) return 0;
    size[px] -= t;
    pos += buy ? t : -t;
    cash += buy ? -t * px : t * px;
    return px;
}
API(kill_switch) void kill_switch(int on) { risk.killed = on; }
API(position) int position() { return pos; }
API(money) int money() { return cash; }
API(depth) int depth(int price) { return price > 0 && price < 256 ? size[price] : 0; }
