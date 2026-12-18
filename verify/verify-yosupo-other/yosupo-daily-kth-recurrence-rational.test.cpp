#define PROBLEM "https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/RationalFunctionCoefficient.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>
int main(){
    namespace ntt=eez::daily::ntt998;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t d;
    std::uint64_t k;
    if(!(std::cin>>d>>k)) return 0;
    std::vector<ntt::mint> a(d),q(d+1);
    q[0]=1;
    std::uint32_t x;
    for(auto& v:a){std::cin>>x;v=x;}
    for(std::size_t i=1;i<=d;++i){std::cin>>x;q[i]=-ntt::mint{x};}
    auto p=ntt::convolution(a,q);
    p.resize(d);
    std::cout<<eez::daily::rational_function_coefficient(
        std::move(p),std::move(q),k,ntt::mint{0},ntt::convolution,
        [](ntt::mint v){return v.inv();}).val()<<'\n';
}
