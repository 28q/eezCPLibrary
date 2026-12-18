#define PROBLEM "https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum"
#include "../../daily/data-structure/RegisteredRectangleAddSum.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using T=eez::daily::ModInt<998244353>;
    using R=eez::daily::RegisteredRectangleAddSum<T>;
    std::size_t n,q;
    if(!(std::cin>>n>>q))return 0;
    std::vector<R::Rectangle> a(n);std::vector<T> weights(n);
    for(std::size_t i=0;i<n;++i){auto& [l,d,r,u]=a[i];std::cin>>l>>d>>r>>u>>weights[i];}
    R grid(a);
    for(std::size_t i=0;i<n;++i)grid.add(a[i],weights[i]);
    while(q--){R::Rectangle r;std::cin>>r.left>>r.bottom>>r.right>>r.top;std::cout<<grid.sum(r)<<'\n';}
}
