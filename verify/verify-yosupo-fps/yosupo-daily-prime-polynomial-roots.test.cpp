#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_root_finding"
#include "../../daily/fps/PrimeFieldPolynomialRoots.hpp"
#include <iostream>
#include <random>
#include <utility>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    constexpr std::uint32_t p=998244353;
    std::size_t n;
    if(!(std::cin>>n))return 0;
    std::vector<eez::daily::ModInt<p>> f(n+1);
    for(auto& x:f)std::cin>>x;
    std::mt19937_64 rng(0x2000500);
    auto ans=eez::daily::prime_field_polynomial_roots<p>(std::move(f),rng);
    std::cout<<ans.size()<<'\n';
    for(std::size_t i=0;i<ans.size();++i)std::cout<<(i?" ":"")<<ans[i];
    std::cout<<'\n';
}
