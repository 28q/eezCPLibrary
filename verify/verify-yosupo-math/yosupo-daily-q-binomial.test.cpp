#define PROBLEM "https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod"
#include "../../daily/math/GaussianBinomial.hpp"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::uint32_t t,p,q;
    if(!(std::cin>>t>>p>>q)) return 0;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a(t);
    std::uint32_t n=0;
    for(auto& [r,k]:a){std::cin>>r>>k;n=std::max(n,r);}
    const eez::daily::GaussianBinomialPrime table(p,q,n);
    for(auto[r,k]:a)std::cout<<table.choose(r,k)<<'\n';
}
