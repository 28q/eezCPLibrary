#define PROBLEM "https://judge.yosupo.jp/problem/composition_of_formal_power_series_large"
#include "../../fast/fps/CompositionPlan.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;namespace ntt=eez::daily::ntt998;
 auto read=[&](){std::vector<ntt::mint> x(n);for(auto& i:x){int z;std::cin>>z;i=z;}return x;};
 auto cv=[](const auto& x,const auto& y){return ntt::convolution(x,y);};
 auto a=read();
 auto b=read();eez::fast::CompositionPlan plan(b,cv);auto z=plan.compose(a);
 for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<z[i].val();}std::cout<<'\n';
}
