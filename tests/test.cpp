#include <cassert>
#include <iostream>
#include "../src/flint.hpp"

int main() {
    OrderBook b;
    b.add({1, false, 100, 4});
    assert(b.add({2, true, 101, 10}) == 4);      // partial fill
    assert(b.bestBid() == 101);
    assert(b.cancel(2) && !b.cancel(2));         // cancel once only
    b.add({3, false, 100, 2});
    b.add({4, false, 100, 2});
    assert(b.add({5, true, 100, 2}) == 2);       // first come first
    assert(!b.cancel(3) && b.cancel(4));
    RiskGate r;
    assert(r.allow(true, 5, 0));
    assert(!r.allow(true, 101, 0));              // size limit
    assert(!r.allow(true, 5, 8));                // position limit
    r.killed = true;
    assert(!r.allow(true, 1, 0));                // kill switch
    std::cout << "All tests passed\n";
}
