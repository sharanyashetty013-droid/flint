#pragma once
// The first, simpler book. Kept to compare speed and results.
#include <algorithm>
#include <list>
#include <map>
#include <unordered_map>
#include "../src/flint.hpp"

class MapBook {
    std::map<int, std::list<Order>> bids, asks;
    std::unordered_map<int, std::list<Order>::iterator> where;
public:
    int add(Order o) {
        auto& other = o.buy ? asks : bids;
        int done = 0;
        while (o.qty > 0 && !other.empty()) {
            auto level = o.buy ? other.begin() : std::prev(other.end());
            if (o.buy ? level->first > o.price : level->first < o.price) break;
            Order& first = level->second.front();
            int t = std::min(o.qty, first.qty);
            o.qty -= t; first.qty -= t; done += t;
            if (first.qty == 0) { where.erase(first.id); level->second.pop_front(); }
            if (level->second.empty()) other.erase(level);
        }
        if (o.qty > 0) {
            auto& q = (o.buy ? bids : asks)[o.price];
            where[o.id] = q.insert(q.end(), o);
        }
        return done;
    }
    bool cancel(int id) {
        auto it = where.find(id);
        if (it == where.end()) return false;
        auto& side = it->second->buy ? bids : asks;
        int price = it->second->price;
        side[price].erase(it->second);
        if (side[price].empty()) side.erase(price);
        where.erase(it);
        return true;
    }
};
