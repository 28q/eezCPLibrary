#define PROBLEM "https://judge.yosupo.jp/problem/general_matching"
#include "../../fast/graph/GallaiEdmonds.hpp"
#include <iostream>
#include <vector>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;
 std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;
 eez::fast::GallaiEdmonds d(n,e);std::cout<<d.size()<<'\n';for(int id:d.matching())std::cout<<e[id].first<<' '<<e[id].second<<'\n';}
