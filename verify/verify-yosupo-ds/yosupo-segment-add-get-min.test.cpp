#define PROBLEM "https://judge.yosupo.jp/problem/segment_add_get_min"
#include "../../daily/data-structure/RollbackLiChao.hpp"

#include <iostream>

using Tree=eez::daily::RollbackLiChao;
struct Query { bool add; Tree::Coord l,r; Tree::Line line; };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<Query> queries;
    std::vector<Tree::Coord> points;
    queries.reserve(std::size_t(n)+q);
    points.reserve(q);
    auto read_line=[&] {
        Query z{true,0,0,{}};
        std::cin>>z.l>>z.r>>z.line.slope>>z.line.intercept;
        z.line.id=Tree::Coord(queries.size());
        queries.push_back(z);
    };
    for(int i=0;i<n;++i) read_line();
    for(int i=0;i<q;++i) {
        int type;
        std::cin>>type;
        if(type==0) read_line();
        else {
            Tree::Coord x;
            std::cin>>x;
            points.push_back(x);
            queries.push_back({false,x,0,{}});
        }
    }
    Tree tree(std::move(points));
    for(auto z:queries) {
        if(z.add) {
            tree.add_segment(z.l,z.r,z.line);
            tree.commit();
        } else if(auto a=tree.query(z.l)) {
            // Library Checker's |a*x+b| is at most 2*10^18.
            std::cout<<static_cast<Tree::Coord>(a->value)<<'\n';
        } else std::cout<<"INFINITY\n";
    }
}
