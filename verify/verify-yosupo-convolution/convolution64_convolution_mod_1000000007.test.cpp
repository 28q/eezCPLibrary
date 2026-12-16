#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_1000000007"
#include <iostream>
#include "../../fast/convolution/Convolution64.hpp"
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    std::size_t n,m;
    if(!(std::cin>>n>>m))return 1;
    std::vector<std::uint64_t> a(n),b(m);
    for(auto* v:{&a,&b})for(auto& x:*v)if(!(std::cin>>x))return 1;
    const auto c=eez::fast::convolution_mod_u64(a,b,1000000007);
    for(std::size_t i=0;i<c.size();++i)std::cout<<c[i]<<(i+1==c.size()?'\n':' ');
}
