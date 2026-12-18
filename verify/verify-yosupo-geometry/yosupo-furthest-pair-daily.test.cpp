#define PROBLEM "https://judge.yosupo.jp/problem/furthest_pair"
#include "../../daily/geometry/PointSetDiameter.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n; std::cin >> n;
        std::vector<eez::daily::IntPoint> p(n);
        for (auto& [x,y] : p) std::cin >> x >> y;
        auto d = eez::daily::point_set_diameter(p);
        std::cout << d->first << ' ' << d->second << '\n';
    }
}
