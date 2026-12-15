#define PROBLEM "https://judge.yosupo.jp/problem/point_add_rectangle_sum"
#include "../../daily/data-structure/RegisteredFenwick2D.hpp"

#include <iostream>

int main() {
    using BIT=eez::daily::RegisteredFenwick2D<long long>;
    struct Operation { int type; long long a,b,c,d; };
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<BIT::Point> points;
    std::vector<Operation> ops;
    points.reserve(std::size_t(n)+q);
    ops.reserve(std::size_t(n)+q);
    for (int i=0;i<n;++i) {
        long long x,y,w;
        std::cin>>x>>y>>w;
        points.emplace_back(x,y);
        ops.push_back({0,x,y,w,0});
    }
    for (int i=0;i<q;++i) {
        int type;
        long long a,b,c,d=0;
        std::cin>>type>>a>>b>>c;
        if (type==0) points.emplace_back(a,b);
        else std::cin>>d;
        ops.push_back({type,a,b,c,d});
    }
    BIT bit(points);
    for (auto [type,a,b,c,d] : ops) {
        if (type==0) bit.add(a,b,c);
        else std::cout<<bit.rectangle(a,c,b,d)<<'\n';
    }
}
