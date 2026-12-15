#define PROBLEM "https://judge.yosupo.jp/problem/three_edge_connected_components"
#include "../../fast/graph/EdgeCutIndex.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;
 eez::fast::EdgeCutIndex f(n,e);
 std::vector<std::vector<int>> g(f.component_count());for(int i=0;i<n;++i)g[f.component(i)].push_back(i);
 std::cout<<g.size()<<'\n';for(auto& v:g){std::cout<<v.size();for(int i:v)std::cout<<' '<<i;std::cout<<'\n';}
}
