#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"
#include "../../daily/data-structure/WaveletMatrix.hpp"
#include <cstddef>
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n);
    for (auto& v : a) std::cin >> v;
    const eez::daily::WaveletMatrix wm(a);
    while (q--) {
        std::size_t l, r;
        int x;
        std::cin >> l >> r >> x;
        std::cout << wm.count(l, r, x) << '\n';
    }
}
