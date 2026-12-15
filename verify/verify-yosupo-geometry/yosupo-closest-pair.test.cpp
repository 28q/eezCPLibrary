#define PROBLEM "https://judge.yosupo.jp/problem/closest_pair"
#include "../../daily/geometry/ClosestPair2D.hpp"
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
        std::vector<eez::daily::ClosestPoint2D> p(n);
        for (auto& e : p) std::cin >> e.x >> e.y;
        const auto result = eez::daily::closest_pair_2d(p).value();
        std::cout << result.first << ' ' << result.second << '\n';
    }
}
