#define PROBLEM "https://judge.yosupo.jp/problem/st_numbering"
#include "../../daily/graph/BipolarOrientation.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int cases;
    if (!(std::cin >> cases)) return 0;
    while (cases--) {
        int n, m, s, t;
        std::cin >> n >> m >> s >> t;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) std::cin >> u >> v;
        const auto result = eez::daily::bipolar_orientation(n, edges, s, t);
        if (result.failure) std::cout << "No\n";
        else {
            std::cout << "Yes\n";
            for (int v = 0; v < n; ++v) std::cout << result.rank[v] << (v + 1 == n ? '\n' : ' ');
        }
    }
}
