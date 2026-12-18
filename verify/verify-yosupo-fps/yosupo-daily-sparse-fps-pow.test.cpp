#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/SparseFormalPowerSeries.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,k;
    std::uint64_t exponent;
    if(!(std::cin>>n>>k>>exponent)) return 0;
    namespace ntt=eez::daily::ntt998;
    using FPS=eez::daily::SparseFormalPowerSeries<ntt::mint>;
    std::vector<FPS::Term> terms;
    terms.reserve(k);
    for(std::size_t j=0;j<k;++j) {
        std::size_t i;std::uint32_t x;
        std::cin>>i>>x;
        terms.push_back({i,ntt::mint(x)});
    }
    const FPS fps(terms);
    const auto ans=fps.power(exponent,n);
    for(std::size_t i=0;i<n;++i) std::cout<<ans[i].val()<<(i+1==n?'\n':' ');
}
