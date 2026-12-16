#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_cliques"
#include "../../fast/graph/CliqueCircuit.hpp"
#include <iostream>
#include <vector>
struct Mod{using T=unsigned;static constexpr T p=998244353;T zero()const{return 0;}T one()const{return 1;}T add(T x,T y)const{return x+y>=p?x+y-p:x+y;}T mul(T x,T y)const{return (uint64_t(x)*y)%p;}};
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;std::vector<unsigned>w(n);for(auto&x:w)std::cin>>x;std::vector<std::pair<int,int>> e(m);for(auto&[u,v]:e)std::cin>>u>>v;eez::fast::CliqueCircuit c(n,e);std::cout<<c.profile(w,Mod{}).total<<'\n';}
