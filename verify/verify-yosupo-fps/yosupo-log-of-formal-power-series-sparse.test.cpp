#define PROBLEM "https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse"
#define LOG
#include "../../fast/fps/EulerEquation.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 using F=eez::daily::ntt998::mint;using E=eez::fast::EulerEquation<F>;
 int n,k;std::cin>>n>>k;std::vector<E::Term> t{{0,{F(0),F(1)}}};std::vector<F> b(n,F(0));
 for(int j=0;j<k;++j){int d,a;std::cin>>d>>a;
#ifdef LOG
   if(d){t.push_back({d,{F(0),F(a)}});b[d]=F(d)*F(a);}
#else
   if(d)t.push_back({d,{F(0)-F(d)*F(a)}});
#endif
 }
#ifdef LOG
 auto r=E::solve(t,b,{{0,F(0)}},0);
#else
 auto r=E::solve(t,b,{{0,F(1)}},0);
#endif
 if(!r.feasible)return 1;
 for(int i=0;i<n;++i)std::cout<<r.particular[i].val()<<(i+1==n?'\n':' ');
}
