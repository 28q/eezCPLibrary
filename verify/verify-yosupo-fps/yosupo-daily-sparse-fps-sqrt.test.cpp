#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/SparseFormalPowerSeries.hpp"
#include "../../daily/math/ModularSquareRoots.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,k;
    if(!(std::cin>>n>>k)) return 0;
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
    const auto root=fps.square_root(n,[](ntt::mint x)->std::optional<ntt::mint> {
        if(const auto r=eez::daily::modular_sqrt_prime(x.val(),ntt::mod)) return ntt::mint(*r);
        return std::nullopt;
    });
    if(!root) { std::cout<<-1<<'\n';return 0; }
    const auto& ans=*root;
    for(std::size_t i=0;i<n;++i) std::cout<<ans[i].val()<<(i+1==n?'\n':' ');
}
