#pragma once
#include <algorithm>
#include <vector>

// Order book with fixed memory: everything is allocated once, at start.
// Limits: price 1..255, id below MAXID, at most CAP waiting orders.
struct Order { int id; bool buy; int price; int qty; };

class OrderBook {
    static const int CAP = 1 << 20, MAXID = 1 << 21;
    struct Node { int id, qty, price, prev, next; bool buy; };
    struct Level { int head = -1, tail = -1; };
    std::vector<Node> pool;      // all order slots
    std::vector<int> slot, free_;
    Level lv[2][256];            // [0]=sell [1]=buy, one queue per price
    int bid = 0, ask = 256;      // best prices

    void remove(int i) {
        Node& n = pool[i];
        Level& l = lv[n.buy][n.price];
        (n.prev < 0 ? l.head : pool[n.prev].next) = n.next;
        (n.next < 0 ? l.tail : pool[n.next].prev) = n.prev;
        slot[n.id] = -1;
        free_.push_back(i);
        while (bid > 0 && lv[1][bid].head < 0) bid--;
        while (ask < 256 && lv[0][ask].head < 0) ask++;
    }
public:
    OrderBook() : pool(CAP), slot(MAXID, -1) {
        free_.reserve(CAP);
        for (int i = CAP - 1; i >= 0; i--) free_.push_back(i);
    }
    // Matches the order and returns traded units. rest=false drops the leftover.
    int add(Order o, bool rest = true) {
        if (o.qty <= 0 || o.price < 1 || o.price > 255 ||
            o.id < 0 || o.id >= MAXID || slot[o.id] >= 0) return 0;
        int done = 0;
        while (o.qty > 0) {
            int p = o.buy ? ask : bid;
            if (o.buy ? p > o.price : (p == 0 || p < o.price)) break;
            int i = lv[!o.buy][p].head;          // oldest order first
            int t = std::min(o.qty, pool[i].qty);
            o.qty -= t; pool[i].qty -= t; done += t;
            if (pool[i].qty == 0) remove(i);
        }
        if (o.qty > 0 && rest && !free_.empty()) {
            int i = free_.back(); free_.pop_back();
            Level& l = lv[o.buy][o.price];
            pool[i] = {o.id, o.qty, o.price, l.tail, -1, o.buy};
            (l.tail < 0 ? l.head : pool[l.tail].next) = i;
            l.tail = i; slot[o.id] = i;
            if (o.buy) bid = std::max(bid, o.price);
            else ask = std::min(ask, o.price);
        }
        return done;
    }
    bool cancel(int id) {
        if (id < 0 || id >= MAXID || slot[id] < 0) return false;
        remove(slot[id]);
        return true;
    }
    int bestBid() const { return bid; }
    int bestAsk() const { return ask == 256 ? 0 : ask; }
};

struct RiskGate {
    int maxQty = 100, maxPos = 10;
    bool killed = false;
    bool allow(bool buy, int qty, int position) const {
        if (killed || qty <= 0 || qty > maxQty) return false;
        int after = buy ? position + qty : position - qty;
        return after <= maxPos && after >= -maxPos;
    }
};
