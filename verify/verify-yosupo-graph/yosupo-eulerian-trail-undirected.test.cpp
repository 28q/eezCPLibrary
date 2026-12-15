#define PROBLEM "https://judge.yosupo.jp/problem/eulerian_trail_undirected"
#include "../../daily/graph/EulerTrailCover.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) std::cin >> u >> v;
        const auto cover = eez::daily::minimum_euler_trail_cover(n, edges, eez::daily::EulerGraph::undirected);
        if (cover.empty()) {
            std::cout << "Yes\n0\n\n";
        } else if (cover.size() != 1) {
            std::cout << "No\n";
        } else {
            std::cout << "Yes\n";
            auto emit = [](const auto& seq) {
                for (std::size_t i = 0; i < seq.size(); ++i)
                    std::cout << seq[i] << (i + 1 == seq.size() ? '\n' : ' ');
            };
            emit(cover[0].vertices);
            emit(cover[0].edges);
        }
    }
}
