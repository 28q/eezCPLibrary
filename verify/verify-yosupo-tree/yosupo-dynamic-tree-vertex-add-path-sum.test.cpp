#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum"
#include "../../fast/tree/PathActionForest.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct Ops{
 using value_type=long long; using tag_type=long long;
 long long identity()const{return 0;}long long combine(long long a,long long b)const{return a+b;}
 long long apply(long long t,long long a,int n)const{return a+t*n;}
 long long compose(long long a,long long b)const{return a+b;}
 long long shifted(long long a,int)const{return a;}long long reversed(long long a,int)const{return a;}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return 0;
 std::vector<Ops::value_type> p(n);
 for(auto& a:p)std::cin>>a;
 eez::fast::PathActionForest<Ops> f(std::move(p),{});
 for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}
 for(int t,u,v;q--;){std::cin>>t>>u;
  if(t==0){int x,y;std::cin>>v>>x>>y;f.cut(u,v);f.link(x,y);}
  if(t==1){
   long long a;std::cin>>a;f.apply(u,u,a);
  }
  if(t==2){std::cin>>v;
   std::cout<<f.fold(u,v)<<'\n';
  }
 }
}
