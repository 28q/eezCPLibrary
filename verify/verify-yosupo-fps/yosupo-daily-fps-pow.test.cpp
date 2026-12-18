#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_formal_power_series"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/FormalPowerSeries.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::uint64_t k;
    if(!(std::cin>>n>>k)) return 0;
    namespace ntt=eez::daily::ntt998;
    std::vector<ntt::mint> a(n);
    for(auto& x:a) { std::uint32_t t;std::cin>>t;x=ntt::mint(t); }
    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const auto ans=fps.power(a,k,n);
    for(std::size_t i=0;i<n;++i) std::cout<<ans[i].val()<<(i+1==n?'\n':' ');
}
