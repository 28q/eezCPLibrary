#define PROBLEM "https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph"
#include "../../fast/graph/DynamicStarCut.hpp"
#include <iostream>
#include <vector>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n,m,q;if(!(std::cin>>n>>m>>q))return 0;
 std::vector<long long> a(n);for(auto& v:a)std::cin>>v;
 std::vector<eez::fast::DynamicStarCut::Edge> e(m);
 for(auto& i:e)std::cin>>i.u>>i.v>>i.weight;
 eez::fast::DynamicStarCut f(a,e);
 while(q--){int v;long long w;std::cin>>v>>w;f.set(v,w);std::cout<<static_cast<long long>(f.minimum())<<'\n';}
}
