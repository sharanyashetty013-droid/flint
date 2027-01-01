// Flint: tick -> order book -> strategy -> risk gate -> order
#include <fstream>
#include <iostream>
#include <string>
#include "flint.hpp"

int main(int argc, char** argv) {
    std::ifstream in(argc > 1 ? argv[1] : "data/orders.txt");
    if (!in) { std::cout << "Cannot open orders file\n"; return 1; }
    OrderBook book; RiskGate risk;
    int position = 0, cash = 0, myId = 1000000;
    std::string cmd;
    while (in >> cmd) {                         // each line is one tick
        if (cmd == "KILL") { risk.killed = true; std::cout << "Kill switch ON\n"; }
        else if (cmd == "C") { int id; in >> id; book.cancel(id); }
        else if (cmd == "N") {
            int id, price, qty; char side; in >> id >> side >> price >> qty;
            book.add({id, side == 'B', price, qty});
        }
        // strategy: buy cheap (ask <= 99), sell dear (bid >= 103)
        bool buy; int px;
        if (book.bestAsk() && book.bestAsk() <= 99) { buy = true; px = book.bestAsk(); }
        else if (position > 0 && book.bestBid() >= 103) { buy = false; px = book.bestBid(); }
        else continue;
        int qty = buy ? 5 : std::min(position, 5);
        if (!risk.allow(buy, qty, position)) { std::cout << "Risk gate: rejected\n"; continue; }
        int t = book.add({++myId, buy, px, qty}, false);
        position += buy ? t : -t;
        cash += buy ? -t * px : t * px;
        std::cout << (buy ? "Bought " : "Sold ") << t << " at " << px << "\n";
    }
    std::cout << "Position: " << position << "  Cash: " << cash << "\n";
}
