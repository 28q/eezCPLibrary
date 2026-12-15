#define PROBLEM "https://judge.yosupo.jp/problem/directedmst"
#include "../../fast/graph/CertifiedArborescence.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);namespace ar=eez::fast::arborescence;
 int n,m,s;if(!(std::cin>>n>>m>>s))return 0;
 std::vector<ar::Edge> e(m);for(auto& x:e)std::cin>>x.from>>x.to>>x.cost;
 auto r=ar::solve(n,s,e);if(!r.feasible)return 1;
 std::cout<<static_cast<long long>(r.cost)<<'\n';
 for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<(i==s?s:e[r.incoming[i]].from);}std::cout<<'\n';
}
