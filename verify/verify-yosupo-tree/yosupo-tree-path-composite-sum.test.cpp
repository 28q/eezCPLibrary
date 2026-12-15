#define PROBLEM "https://judge.yosupo.jp/problem/tree_path_composite_sum"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/tree/RerootMessages.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, x;
    if (!(std::cin >> n)) return 0;
    using M = eez::daily::ntt998::mint;
    using Pair = std::pair<M, M>; // (count, sum).
    std::vector<M> a(n);
    for (auto& y : a) { std::cin >> x; y = x; }
    std::vector<std::pair<int, int>> edges(n - 1);
    std::vector<Pair> affine(n - 1);
    for (int i = 0; i + 1 < n; ++i) {
        int b, c;
        std::cin >> edges[i].first >> edges[i].second >> b >> c;
        affine[i] = {b, c};
    }
    const auto result = eez::daily::reroot_messages(n, edges, Pair{},
        [](Pair x, Pair y) { return Pair{x.first + y.first, x.second + y.second}; },
        [&](std::size_t i, int from, int, Pair agg) {
            const auto [b, c] = affine[i];
            const M count = agg.first + 1;
            return Pair{count, b * (agg.second + a[from]) + c * count};
        },
        [&](int v, Pair agg) { return agg.second + a[v]; });
    for (int i = 0; i < n; ++i)
        std::cout << result.vertices[i].val() << (i + 1 == n ? '\n' : ' ');
}
