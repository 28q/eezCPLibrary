#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d"
#include "../../daily/fps/BivariateSeriesInverse.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily;
    std::size_t n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<ntt998::mint> f(n*m);
    for (auto& value:f) {
        std::uint32_t x;
        std::cin>>x;
        value=x;
    }
    const auto g=bivariate_series_inverse<ntt998::mint>(f,n,m,ntt998::convolution);
    for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j)
        std::cout<<g[i*m+j].val()<<(j+1==m?'\n':' ');
}
