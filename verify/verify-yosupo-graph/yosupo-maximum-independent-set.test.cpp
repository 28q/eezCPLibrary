#define PROBLEM "https://judge.yosupo.jp/problem/maximum_independent_set"
#include "../../daily/graph/IndependentSetIndex.hpp"
#include <bit>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    const eez::daily::IndependentSetIndex index(std::vector<std::int64_t>(n, 1), edges);
    auto remaining = index.best(index.full_mask()).value().vertices;
    std::cout << std::popcount(remaining) << '\n';
    while (remaining) {
        std::cout << std::countr_zero(remaining);
        remaining &= remaining - 1;
        std::cout << (remaining ? ' ' : '\n');
    }
}
