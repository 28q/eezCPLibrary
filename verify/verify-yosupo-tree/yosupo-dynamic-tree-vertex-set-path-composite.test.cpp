#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite"
#include "../../fast/tree/PathActionForest.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct Ops{
 struct value_type{long long a,b;}; using tag_type=int;
 value_type identity()const{return {1,0};}
 value_type combine(value_type a,value_type b)const{return {b.a*a.a%mod,(b.a*a.b+b.b)%mod};}
 value_type apply(int,value_type a,int)const{return a;}
 int compose(int,int)const{return 0;}int shifted(int,int)const{return 0;}int reversed(int,int)const{return 0;}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return 0;
 std::vector<Ops::value_type> p(n);
 for(auto& [a,b]:p)std::cin>>a>>b;
 eez::fast::PathActionForest<Ops> f(std::move(p),{});
 for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}
 for(int t,u,v;q--;){std::cin>>t>>u;
  if(t==0){int x,y;std::cin>>v>>x>>y;f.cut(u,v);f.link(x,y);}
  if(t==1){
   long long a,b;std::cin>>a>>b;f.set(u,{a,b});
  }
  if(t==2){std::cin>>v;
   long long x;std::cin>>x;auto [a,b]=f.fold(u,v);std::cout<<(a*x+b)%mod<<'\n';
  }
 }
}
