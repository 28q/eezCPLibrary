#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_polynomials"
#define INVERSE
#include "../../fast/fps/PolyEuclid.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;
 using F=eez::daily::ntt998::mint;using P=std::vector<F>;
 P a(n),b(m);for(auto* v:{&a,&b})for(auto& x:*v){int z;std::cin>>z;x=F(z);}
 auto conv=[](const P& x,const P& y){return eez::daily::ntt998::convolution(x,y);};
 eez::fast::PolyEuclid<F,decltype(conv)> euclid(conv);
 auto write=[](const P& v){for(size_t i=0;i<v.size();++i){if(i)std::cout<<' ';std::cout<<v[i].val();}std::cout<<'\n';};
#ifdef INVERSE
 auto z=euclid.inverse(a,b);if(!z){std::cout<<"-1\n";return 0;}std::cout<<z->size()<<'\n';write(*z);
#else
 auto [q,r]=euclid.divide(a,b);std::cout<<q.size()<<' '<<r.size()<<'\n';write(q);write(r);
#endif
}
