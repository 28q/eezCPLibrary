#define PROBLEM "https://judge.yosupo.jp/problem/multivariate_convolution"
#include "../../fast/fps/BoxSeries.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int k;if(!(std::cin>>k))return 0;
 namespace ntt=eez::daily::ntt998;using F=ntt::mint;
 auto tr=[](std::vector<F>& v,bool inv){if(inv)ntt::detail::transform<true>(v);else ntt::detail::transform<false>(v);};
 std::vector<int> d(k);for(int& i:d)std::cin>>i;
 eez::fast::BoxSeries<F,decltype(tr)> f(d,tr);int n=f.size();
 std::vector<F> a(n),b(n);for(auto* q:{&a,&b})for(auto& x:*q){int v;std::cin>>v;x=v;}
 auto c=f.multiply(a,b);for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<c[i].val();}std::cout<<'\n';
}
