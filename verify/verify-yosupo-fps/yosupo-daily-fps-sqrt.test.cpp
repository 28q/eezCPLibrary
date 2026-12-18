#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_of_formal_power_series"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/FormalPowerSeries.hpp"
#include "../../daily/math/ModularSquareRoots.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if(!(std::cin>>n)) return 0;
    namespace ntt=eez::daily::ntt998;
    std::vector<ntt::mint> a(n);
    for(auto& x:a) { std::uint32_t t;std::cin>>t;x=ntt::mint(t); }
    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const auto root=fps.square_root(a,n,[](ntt::mint x)->std::optional<ntt::mint> {
        if(const auto r=eez::daily::modular_sqrt_prime(x.val(),ntt::mod)) return ntt::mint(*r);
        return std::nullopt;
    });
    if(!root) { std::cout<<-1<<'\n';return 0; }
    const auto& ans=*root;
    for(std::size_t i=0;i<n;++i) std::cout<<ans[i].val()<<(i+1==n?'\n':' ');
}
