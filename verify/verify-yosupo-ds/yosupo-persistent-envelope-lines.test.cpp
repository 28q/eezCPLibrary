#define PROBLEM "https://judge.yosupo.jp/problem/line_add_get_min"
#include "../../daily/data-structure/PersistentLiChao.hpp"
#include <iostream>
#include <utility>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using P=eez::daily::PersistentLiChao;
    int n,q;if(!(std::cin>>n>>q))return 0;
    std::vector<P::Line> initial(n);
    for(int i=0;i<n;++i){std::cin>>initial[i].a>>initial[i].b;initial[i].id=i;}
    struct Op{int type;P::I x,y;};
    std::vector<Op> ops(q);std::vector<P::I> xx;
    for(auto& v:ops){
        std::cin>>v.type>>v.x;
        if(v.type==0)std::cin>>v.y;else xx.push_back(v.x);
    }
    P env(std::move(xx));P::Version v=0;
    for(auto f:initial)v=env.add_line(v,f);
    for(int i=0;i<q;++i){
        auto [t,x,y]=ops[i];
        if(!t)v=env.add_line(v,{x,y,n+i});
        else std::cout<<env.query(v,x)->value<<'\n';
    }
}
