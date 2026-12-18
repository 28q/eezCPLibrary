#define PROBLEM "https://judge.yosupo.jp/problem/static_range_mode_query"
#include "../../daily/data-structure/RangeModeIndex.hpp"
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    eez::daily::RangeModeIndex<int> index(a);
    while (q--) {
        std::size_t l, r;
        std::cin >> l >> r;
        auto answer = index.mode(l, r);
        std::cout << answer->value << ' ' << answer->frequency << '\n';
    }
}
