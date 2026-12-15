#define PROBLEM "https://judge.yosupo.jp/problem/all_furthest_neighbors"
#include "../../daily/geometry/ConvexFarthest.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<eez::daily::ConvexFarthestPoint> p(n);
        for (auto& e : p) std::cin >> e.x >> e.y;
        const auto result = eez::daily::convex_farthest_vertices(p);
        for (int i = 0; i < n; ++i)
            std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
    }
}
