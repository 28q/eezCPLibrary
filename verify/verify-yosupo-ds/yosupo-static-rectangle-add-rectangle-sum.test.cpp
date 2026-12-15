#define PROBLEM "https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum"
#include "../../daily/data-structure/SeparableRectangleSum.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <iostream>

using Mint=eez::daily::ntt998::mint;
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<eez::daily::WeightedRectangle<int,Mint>> updates(n);
    for(auto& update:updates) {
        auto& [l,d,r,u]=update.box;
        int w;
        std::cin>>l>>d>>r>>u>>w;
        update.weight=Mint(w);
    }
    std::vector<eez::daily::HalfOpenRectangle<int>> queries(q);
    for(auto& [l,d,r,u]:queries) std::cin>>l>>d>>r>>u;
    auto prefix=[](int x){return Mint(x);};
    auto result=eez::daily::separable_rectangle_sum<int,Mint>(updates,queries,prefix,prefix);
    for(auto x:result) std::cout<<x.val()<<'\n';
}
