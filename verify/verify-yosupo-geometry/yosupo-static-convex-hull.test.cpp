#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"
#include "../../daily/geometry/ConvexPolygonIndex.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin>>t)) return 0;
    using Index=eez::daily::ConvexPolygonIndex;
    while(t--) {
        int n;
        std::cin>>n;
        std::vector<Index::Point> p(n);
        for(auto& a:p) std::cin>>a.x>>a.y;
        Index index(std::move(p));
        auto hull=index.vertices();
        std::cout<<hull.size()<<'\n';
        for(auto [x,y]:hull) std::cout<<x<<' '<<y<<'\n';
    }
}
