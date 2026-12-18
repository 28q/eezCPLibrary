#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"
#include "../../daily/data-structure/OfflinePointRectangleSum.hpp"
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<WeightedPoint2D<int, long long>> points(n);
    std::vector<QueryRectangle<int>> queries(q);
    for (auto& p : points) std::cin >> p.x >> p.y >> p.weight;
    for (auto& r : queries) std::cin >> r.xl >> r.yl >> r.xr >> r.yr;
    for (auto x : offline_point_rectangle_sum(std::move(points), queries)) std::cout << x << '\n';
}
