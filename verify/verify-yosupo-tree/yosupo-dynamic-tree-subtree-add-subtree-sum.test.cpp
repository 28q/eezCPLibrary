#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum"
#include "../../fast/tree/TourForest.hpp"
#include <iostream>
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
 eez::fast::TourForest<Add> f(a,{});
 for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}
 for(int i=0,t,u,v;i<q;++i){
  std::cin>>t>>u>>v;
  if(t==0){int w,x; std::cin>>w>>x; f.cut(u,v); f.link(w,x);}
  else if(t==1){long long d; std::cin>>d; f.apply_side(u,v,d);}
  else std::cout<<*f.fold_side(u,v)<<'\n';
 }
}
