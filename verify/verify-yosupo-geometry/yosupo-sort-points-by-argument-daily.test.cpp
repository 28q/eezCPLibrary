#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"
#include "../../daily/geometry/ArgumentSort.hpp"
#include <iostream>

struct Point { long long x, y; };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin>>n)) return 0;
    std::vector<Point> p(n);
    for (auto& [x,y]:p) std::cin>>x>>y;
    eez::daily::sort_by_argument(p);
    for (auto [x,y]:p) std::cout<<x<<' '<<y<<'\n';
}
