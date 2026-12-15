#define PROBLEM "https://judge.yosupo.jp/problem/minimum_enclosing_circle"
#include "../../daily/geometry/MinimumEnclosingCircle.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<eez::daily::CirclePoint> p(n);
    for (auto& e : p) std::cin >> e.x >> e.y;
    const eez::daily::MinimumEnclosingCircle circle(p);
    for (const auto& e : p)
        std::cout << (circle.locate(e) == eez::daily::MinimumEnclosingCircle::Location::boundary);
    std::cout << '\n';
}
