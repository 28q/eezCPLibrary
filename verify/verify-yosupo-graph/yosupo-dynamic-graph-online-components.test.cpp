#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum"
#include "../../fast/graph/DynamicComponents.hpp"
#include <iostream>
#include <cstdint>
#include <unordered_map>
struct Add {
 using value_type=long long;using action_type=long long;
 long long identity()const{return 0;} long long combine(long long a,long long b)const{return a+b;}
 long long apply(long long d,long long a,int s)const{return a+d*s;}
 long long compose(long long a,long long b)const{return a+b;}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n,q; if(!(std::cin>>n>>q))return 0;
 std::vector<long long> a(n);for(auto& x:a)std::cin>>x;
 eez::fast::DynamicComponents<Add> f(a,{});
 std::unordered_map<std::uint64_t,int> ids;ids.reserve(q);
 for(int i=0,t,u;i<q;++i){
  std::cin>>t>>u;
  if(t<2){int v;std::cin>>v;auto k=(std::uint64_t(std::min(u,v))<<32)|std::uint32_t(std::max(u,v));if(t==0)ids.emplace(k,f.insert(u,v));else{f.erase(ids.at(k));ids.erase(k);}}
  else if(t==2){long long d;std::cin>>d;f.set(u,f.get(u)+d);}
  else std::cout<<f.fold(u)<<'\n';
 }
}
