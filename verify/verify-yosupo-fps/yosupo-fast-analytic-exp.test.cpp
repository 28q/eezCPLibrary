#define PROBLEM "https://judge.yosupo.jp/problem/exp_of_formal_power_series"
#include "../../fast/fps/Analytic998.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    std::size_t n; if(!(std::cin>>n))return 0;
    using namespace eez::fps998;
    poly f(n);for(auto& x:f)std::cin>>x;
    const auto g=exp(f,n);
    for(std::size_t i=0;i<n;++i)std::cout<<g[i].val()<<(i+1==n?'\n':' ');
}
