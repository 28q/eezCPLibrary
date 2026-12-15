#define PROBLEM "https://judge.yosupo.jp/problem/exp_of_formal_power_series"
#include "../../daily/convolution/RelaxedConvolution.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <iostream>

namespace ntt=eez::daily::ntt998;
using Mint=ntt::mint;
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,input;
    if (!(std::cin>>n>>input)) return 0;
    std::vector<Mint> inv(n);
    if(n>1) inv[1]=1;
    eez::daily::RelaxedConvolution online(Mint{},ntt::convolution);
    Mint g=1;
    std::cout<<'1';
    for(int i=1;i<n;++i) {
        std::cin>>input;
        if(i>1) inv[i]=-Mint(ntt::mod/i)*inv[ntt::mod%i];
        g=online.push(Mint(i)*Mint(input),g)*inv[i];
        std::cout<<' '<<g.val();
    }
    std::cout<<'\n';
}
