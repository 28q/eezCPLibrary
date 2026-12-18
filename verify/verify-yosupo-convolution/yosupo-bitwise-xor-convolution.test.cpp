#define PROBLEM "https://judge.yosupo.jp/problem/bitwise_xor_convolution"
#include "../../daily/convolution/WalshHadamard.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
#include <utility>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int k;
    if (!(std::cin>>k)) return 0;
    const std::size_t n=std::size_t{1}<<k;
    std::vector<eez::daily::ntt998::mint> a(n),b(n);
    for (auto* arr : {&a,&b}) for(auto& x:*arr) {
        std::uint32_t u;
        std::cin>>u;
        x=u;
    }
    auto c=eez::daily::xor_convolution(std::move(a),std::move(b));
    for(std::size_t i=0;i<n;++i) std::cout<<c[i].val()<<(i+1==n?'\n':' ');
}
