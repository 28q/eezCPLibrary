#define PROBLEM "https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums"
#define INVERSE
#include "../../fast/math/QuotientAlgebra.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int t;std::cin>>t;
 using F=eez::daily::ntt998::mint;using Q=eez::fast::QuotientAlgebra<F>;
 while(t--){uint64_t n;std::cin>>n;Q q(n);std::vector<F> a(q.size());for(F& x:a){int z;std::cin>>z;x=F(z);}
#ifdef INVERSE
 auto c=q.inverse(a,a[0].inv());
#else
 std::vector<F> b(q.size());for(F& x:b){int z;std::cin>>z;x=F(z);}auto c=q.product(a,b);
#endif
 for(int i=0;i<q.size();++i)std::cout<<c[i].val()<<(i+1==q.size()?'\n':' ');
 }
}
