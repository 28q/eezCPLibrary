#define PROBLEM "https://judge.yosupo.jp/problem/product_of_polynomial_sequence"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/PolynomialProductMany.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if(!(std::cin>>n)) return 0;
    namespace ntt=eez::daily::ntt998;
    std::vector<std::vector<ntt::mint>> f(n);
    for(auto& a:f) {
        std::size_t d;std::cin>>d;
        a.resize(d+1);
        for(auto& x:a) { std::uint32_t v;std::cin>>v;x=ntt::mint(v); }
    }
    const auto g=eez::daily::polynomial_product_many(std::move(f),ntt::convolution);
    for(std::size_t i=0;i<g.size();++i) std::cout<<g[i].val()<<(i+1==g.size()?'\n':' ');
}
