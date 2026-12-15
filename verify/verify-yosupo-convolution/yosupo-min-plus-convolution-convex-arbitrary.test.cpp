#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary"
#include "../../daily/convolution/ConvexKernelMin.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::int64_t> a(n), b(m);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    const auto result = eez::daily::minplus_convex_arbitrary(a, b);
    // This judge's input bound makes every sum fit in int64_t.
    for (std::size_t i = 0; i < result.size(); ++i)
        std::cout << static_cast<std::int64_t>(result[i]) << (i + 1 == result.size() ? '\n' : ' ');
}
