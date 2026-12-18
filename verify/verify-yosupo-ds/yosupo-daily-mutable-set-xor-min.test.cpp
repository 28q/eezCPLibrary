#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"
#include "../../daily/data-structure/BinaryXorMultiset.hpp"
#include <cstdint>
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    eez::daily::BinaryXorMultiset<30> s;
    while (q--) {
        int type;
        std::uint64_t x;
        std::cin >> type >> x;
        if (type==0) { if (!s.count(x)) s.insert(x); }
        else if (type==1) s.erase_one(x);
        else std::cout << (x^*s.min_xor_key(x)) << '\n';
    }
}
