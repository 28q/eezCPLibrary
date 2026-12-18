#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_taylor_shift"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/TaylorShift.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    namespace ntt = eez::daily::ntt998;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::uint32_t c;
    if (!(std::cin >> n >> c)) return 0;
    std::vector<ntt::mint> f(n);
    for (auto& x : f) {
        std::uint32_t a;
        std::cin >> a;
        x = a;
    }
    const auto g = eez::daily::taylor_shift<ntt::mint>(
        f, c, 0, 1, ntt::convolution, [](ntt::mint a) { return a.inv(); });
    for (std::size_t i = 0; i < n; ++i)
        std::cout << (i ? " " : "") << g[i].val();
    std::cout << '\n';
}
