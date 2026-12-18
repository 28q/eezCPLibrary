#define PROBLEM "https://judge.yosupo.jp/problem/unionfind_with_potential"
#include "../../daily/data-structure/PotentialUnionFind.hpp"
#include <iostream>
constexpr int mod=998244353;
int main(){
    std::cin.tie(nullptr)->sync_with_stdio(false);
    auto plus=[](int a,int b){int s=a+b;return s>=mod?s-mod:s;};
    auto inv=[](int a){return a?mod-a:0;};
    int n,q;std::cin>>n>>q;
    eez::daily::PotentialUnionFind uf(n,0,plus,inv);
    for(;q--;){
        int t,u,v;std::cin>>t>>u>>v;
        if(t==0){int x;std::cin>>x;std::cout<<uf.impose(u,v,x)<<'\n';}
        else std::cout<<uf.relation(u,v).value_or(-1)<<'\n';
    }
}
