#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/math/PartialBellPolynomials.hpp"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,k;
    if(!(std::cin>>n>>k)) return 0;
    namespace ntt=eez::daily::ntt998;
    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const std::vector<ntt::mint> weights(n,ntt::mint(1));
    const auto ans=eez::daily::partial_bell_column<ntt::mint>(weights,n,k,fps);
    for(auto i=k;i<=n;++i) std::cout<<ans[i].val()<<(i==n?'\n':' ');
}
