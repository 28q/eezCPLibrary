#define PROBLEM "https://judge.yosupo.jp/problem/gcd_convolution"
#include <iostream>
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/convolution/DivisorConvolution.hpp"
int main() {
    using namespace eez::daily;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin>>n)) return 0;
    std::vector<ntt998::mint> a(n),b(n);
    for(auto* v:{&a,&b}) for(auto& x:*v){int y; std::cin>>y; x=y;}
    const auto c=divisor_convolution(std::move(a),std::move(b),DivisorFold::gcd);
    for(std::size_t i=0;i<n;++i) std::cout<<c[i].val()<<(i+1==n?'\n':' ');
}
