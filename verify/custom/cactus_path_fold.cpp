#include <algorithm>
#include <iostream>
#include <vector>
#include "../../daily/graph/CactusPathFold.hpp"

int main() {
    // Saturating path counts: just need to distinguish one from multiple paths.
    constexpr auto add = [](int a, int b) { return std::min(2, a+b); };
    constexpr auto mul = [](int a, int b) { return std::min(2, a*b); };
    using Fold = eez::daily::CactusPathFold<int, decltype(add), decltype(mul)>;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    if (!(std::cin >> n >> m >> q) || n < 0 || m < 0 || q < 0) return 1;
    std::vector<Fold::Edge> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (!(std::cin >> u >> v) || u <= 0 || v <= 0) return 1;
        edges.push_back({u-1,v-1,1,1});
    }
    const Fold fold(n, edges, 1, add, mul);
    for (int i = 0; i < q; ++i) {
        int u, v;
        if (!(std::cin >> u >> v) || u <= 0 || v <= 0) return 1;
        std::cout << (fold.fold(u-1,v-1) == 1 ? "Yes\n" : "No\n");
    }
}
