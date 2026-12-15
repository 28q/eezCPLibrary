#define PROBLEM "https://judge.yosupo.jp/problem/mul_mod2n_convolution"
#define POW2
#include "../../fast/convolution/ResidueProduct.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){std::cin.tie(nullptr)->sync_with_stdio(false);int d;if(!(std::cin>>d))return 0;
#ifdef POW2
 eez::fast::ResidueProduct f(2,d);
#else
 eez::fast::ResidueProduct f(d,1);
#endif
 namespace ntt=eez::daily::ntt998;int n=f.size();std::vector<ntt::mint>a(n),b(n);
 for(auto* x:{&a,&b})for(auto& y:*x){int v;std::cin>>v;y=v;}
 auto z=f.multiply(a,b,[](const auto& a,const auto& b){return ntt::convolution(a,b);});for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<z[i].val();}std::cout<<'\n';}
