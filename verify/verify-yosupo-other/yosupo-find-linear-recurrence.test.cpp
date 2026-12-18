#define PROBLEM "https://judge.yosupo.jp/problem/find_linear_recurrence"
#include "../../daily/dp/BerlekampMassey.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    eez::daily::BerlekampMassey<eez::daily::ntt998::mint> bm;
    while (n--) {
        std::uint32_t v;
        std::cin >> v;
        bm.push(v);
    }
    const auto c = bm.coefficients();
    std::cout << c.size() << '\n';
    for (std::size_t i = c.size(); i > 0; --i) std::cout << c[i-1].val() << (i == 1 ? '\n' : ' ');
    if (c.empty()) std::cout << '\n';
}
