#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"
#include "../../daily/data-structure/SegmentTreeBeats.hpp"
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    eez::daily::SegmentTreeBeats tree(a);
    while (q--) {
        int type;
        std::size_t l, r;
        std::cin >> type >> l >> r;
        if (type == 3) { std::cout << tree.fold(l, r).sum << '\n'; continue; }
        long long x;
        std::cin >> x;
        if (type == 0) tree.chmin(l, r, x);
        if (type == 1) tree.chmax(l, r, x);
        if (type == 2) tree.add(l, r, x);
    }
}
