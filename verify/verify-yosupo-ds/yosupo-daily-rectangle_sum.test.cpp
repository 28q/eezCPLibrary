#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"
#include "../../daily/data-structure/WaveletRangeSum.hpp"
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,q;
    if(!(std::cin>>n>>q))return 0;
    std::vector<std::tuple<int,int,long long>> a(n);
    for(auto& [x,y,w]:a)std::cin>>x>>y>>w;
    std::sort(a.begin(),a.end());
    std::vector<int> xs,ys;std::vector<long long> ws;
    for(auto [x,y,w]:a){xs.push_back(x);ys.push_back(y);ws.push_back(w);}
    const eez::daily::WaveletRangeSum table(ys,ws);
    while(q--){
        int l,d,r,u;std::cin>>l>>d>>r>>u;
        auto left=std::lower_bound(xs.begin(),xs.end(),l)-xs.begin();
        auto right=std::lower_bound(xs.begin(),xs.end(),r)-xs.begin();
        std::cout<<table.box_sum(left,right,d,u)<<'\n';
    }
}
