#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"
#include "../../daily/geometry/ConvexHull.hpp"
#include <iostream>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n; std::cin >> n;
        std::vector<eez::daily::IntPoint> p(n);
        for (auto& [x,y] : p) std::cin >> x >> y;
        auto h = eez::daily::convex_hull(std::move(p));
        std::cout << h.size() << '\n';
        for (auto [x,y] : h) std::cout << x << ' ' << y << '\n';
    }
}
