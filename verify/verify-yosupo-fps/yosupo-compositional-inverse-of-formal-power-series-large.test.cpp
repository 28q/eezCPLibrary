#define PROBLEM "https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large"
#include "../../fast/fps/CompositionPlan.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;namespace ntt=eez::daily::ntt998;
 auto read=[&](){std::vector<ntt::mint> x(n);for(auto& i:x){int z;std::cin>>z;i=z;}return x;};
 auto cv=[](const auto& x,const auto& y){return ntt::convolution(x,y);};
 auto a=read();
 auto z=eez::fast::revert_series(a,a[1].inv(),cv);
 for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<z[i].val();}std::cout<<'\n';
}
