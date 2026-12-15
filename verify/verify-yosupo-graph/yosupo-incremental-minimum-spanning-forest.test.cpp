#define PROBLEM "https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest"
#include "../../fast/graph/IntervalMSF.hpp"
#include <iostream>
#include <cassert>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<eez::fast::interval_msf::Edge> a(m);
 for(int i=0;i<m;i++){auto& e=a[i];std::cin>>e.u>>e.v>>e.weight;e.l=i;e.r=m;}
 auto f=eez::fast::interval_msf::solve(n,m,a);
 std::vector<int> removed(m,-1);
 for(int i=0;i<m;i++){
  const auto& v=f.active[i];
  if(v.empty()){assert(removed[i]==-1);removed[i]=i;}
  else {
   assert(v.size()==1&&v.front().first==i);
   const int j=v.front().second;
   if(j<m){assert(removed[j]==-1);removed[j]=i;}
  }
 }
 for(int i=0;i<m;i++)std::cout<<removed[i]<<(i+1==m?'\n':' ');
}
