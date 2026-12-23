// Local official-fixture driver for USACO January 2023 Silver: Find and Replace.
#include "../daily/string/GlobalSymbolReplacementPlan.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
int main() {
    int t;
    if (!(std::cin >> t)) return 1;
    const std::string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    while (t--) {
        std::string a,b;
        if (!(std::cin >> a >> b)) return 1;
        const auto plan = eez::daily::global_symbol_replacement_plan(a,b,alphabet);
        if (!plan) { std::cout << "-1\n"; continue; }
        for (auto [x,y] : *plan) std::replace(a.begin(), a.end(), x, y);
        assert(a == b);
        std::cout << plan->size() << '\n';
    }
}
