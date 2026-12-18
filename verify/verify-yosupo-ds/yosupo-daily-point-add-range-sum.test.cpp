#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"
#include "../../daily/data-structure/FenwickTree.hpp"
#include <iostream>
int main() {
    std::cin.tie(nullptr)->sync_with_stdio(false);
    int n,q; std::cin>>n>>q;
    std::vector<long long> a(n);
    for(auto& x:a) std::cin>>x;
    eez::daily::FenwickTree bit(std::move(a));
    for(;q--;){
        int t,i; std::cin>>t>>i;
        if(t==0){ long long v; std::cin>>v; bit.add(i,v); }
        else { int r; std::cin>>r; std::cout<<bit.sum(i,r)<<'\n'; }
    }
}
