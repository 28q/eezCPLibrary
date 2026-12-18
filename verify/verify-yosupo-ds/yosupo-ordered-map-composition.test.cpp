#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"
#include "../../daily/data-structure/OrderedFoldMap.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>
#include <utility>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M=eez::daily::ModInt<998244353>;
    using F=std::pair<M,M>;
    auto combine=[](F left,F right){return F{right.first*left.first,right.first*left.second+right.second};};
    eez::daily::OrderedFoldMap<int,F,decltype(combine)> table({1,0},combine);
    int n,q;
    if(!(std::cin>>n>>q))return 0;
    for(int i=0;i<n;++i){F f;std::cin>>f.first>>f.second;table.set(i,f);}
    while(q--){
        int t;std::cin>>t;
        if(!t){int i;F f;std::cin>>i>>f.first>>f.second;table.set(i,f);}
        else{int l,r;M x;std::cin>>l>>r>>x;auto [a,b]=table.range_fold(l,r);std::cout<<a*x+b<<'\n';}
    }
}
