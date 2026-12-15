#define PROBLEM "https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence"
#include "../../fast/fps/RecurrenceWindow.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int d,m;std::uint64_t k;if(!(std::cin>>d>>k>>m))return 0;
 namespace ntt=eez::daily::ntt998;using F=ntt::mint;std::vector<F> a(d),c(d);for(auto* p:{&a,&c})for(auto& x:*p){int i;std::cin>>i;x=i;}
 auto tr=[](std::vector<F>& x,bool inv){if(inv)ntt::detail::transform<true>(x);else ntt::detail::transform<false>(x);};
 eez::fast::RecurrenceWindow<F,decltype(tr)> v(c,k,m,tr);auto answer=v.apply(a);for(int i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<answer[i].val();}std::cout<<'\n';
}
