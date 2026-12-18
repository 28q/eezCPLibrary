#define PROBLEM "https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/ConsecutiveSampleShift.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    namespace ntt=eez::daily::ntt998;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,m;
    std::uint32_t c;
    if(!(std::cin>>n>>m>>c))return 0;
    std::vector<ntt::mint> f(n);
    for(auto& a:f){std::uint32_t x;std::cin>>x;a=x;}
    const auto g=eez::daily::consecutive_sample_shift<ntt::mint>(
        f,c,m,0,1,ntt::convolution,[](ntt::mint x){return x.inv();});
    for(std::size_t i=0;i<g.size();++i)std::cout<<(i?" ":"")<<g[i].val();
    std::cout<<'\n';
}
