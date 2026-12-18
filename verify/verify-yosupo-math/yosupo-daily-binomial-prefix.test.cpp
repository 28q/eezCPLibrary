#define PROBLEM "https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient"
#include "../../daily/math/BinomialPrefixQueries.hpp"
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t t;
    if(!(std::cin>>t))return 0;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> q(t);
    for(auto& [n,k]:q)std::cin>>n>>k;
    for(auto a:eez::daily::binomial_prefix_queries(q,998244353))std::cout<<a<<'\n';
}
