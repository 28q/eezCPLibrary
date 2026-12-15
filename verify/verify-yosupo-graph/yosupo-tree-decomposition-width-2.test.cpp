#define PROBLEM "https://judge.yosupo.jp/problem/tree_decomposition_width_2"
#include "../../fast/graph/WidthOrder.hpp"
#include <iostream>
#include <string>
#include <algorithm>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 std::string p,tw;int n,m;
 if(!(std::cin>>p>>tw>>n>>m))return 0;
 std::vector<std::pair<int,int>> e(m);
 for(auto&[u,v]:e){std::cin>>u>>v;--u;--v;}
 const auto a=eez::fast::width_order::find(n,e,2);
 if(a.status==eez::fast::width_order::Status::impossible){std::cout<<"-1\n";return 0;}
 if(a.status!=eez::fast::width_order::Status::found)throw std::logic_error("width 2 must be exact");
 std::cout<<"s td "<<n<<" 2 "<<n<<'\n';
 for(int i=0;i<n;i++){
  std::cout<<"b "<<i+1;
  for(int v:a.bags[i])std::cout<<' '<<v+1;
  std::cout<<'\n';
 }
 for(int i=0;i<n;i++)if(a.parent[i]>=0)std::cout<<i+1<<' '<<a.parent[i]+1<<'\n';
}
