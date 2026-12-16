#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit"
#define LIMIT
#include "../../fast/fps/GeometricSum.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 using Z=eez::daily::ntt998::mint;using G=eez::fast::GeometricSum<Z>;
#ifdef POLY
 int n;std::cin>>n;std::vector<Z>a(n);for(auto&x:a){int k;std::cin>>k;x=Z(k);}
 auto b=G::antidifference(Z(1),Z(1),a,[](const auto&x,const auto&y){return eez::daily::ntt998::convolution(x,y);});
 for(int i=0;i<=n;++i)std::cout<<b[i].val()<<(i==n?'\n':' ');
#else
 int r,d;std::cin>>r>>d;
#ifdef LIMIT
 std::cout<<G::power(Z(r),d).limit().val()<<'\n';
#else
 uint64_t n;std::cin>>n;std::cout<<G::power(Z(r),d).prefix(n).val()<<'\n';
#endif
#endif
}
