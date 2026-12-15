#define PROBLEM "https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root"
#define FIXED
#include "../../fast/tree/DynamicReroot.hpp"
#include <iostream>
struct Policy{
 using I=long long;static constexpr I mod=998244353;
 using vertex_type=I;struct A{I x,y;};using edge_type=A;using value_type=A;struct map_type{I a,b,p,q,k;};
 A identity()const{return {0,0};}
 A combine(A a,A b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}
 A finish(I v,A x)const{return {(x.x+v)%mod,(x.y+1)%mod};}
 A lift(A e,A v)const{return {(e.x*v.x+e.y*v.y)%mod,v.y};}
 map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return {e.x,e.y,c.x,c.y,1};}
 map_type identity_map()const{return {1,0,0,0,1};}
 map_type constant(A v)const{return {0,0,v.x,v.y,0};}
 A apply(map_type a,A b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}
 map_type compose(map_type a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return 0;
 std::vector<long long> x(n);for(auto& y:x)std::cin>>y;
 using D=eez::fast::DynamicReroot<Policy>;std::vector<D::Edge> e(n-1);
 for(auto& y:e){std::cin>>y.u>>y.v>>y.uv.x>>y.uv.y;y.vu=y.uv;}
 D d(std::move(x),std::move(e),{});
 for(int t,j;q--;){std::cin>>t>>j;long long u,v;std::cin>>u;if(t==0)d.set_vertex(j,u);else{std::cin>>v;d.set_edge(j,{u,v},{u,v});}
  int r=0;
#ifndef FIXED
  std::cin>>r;
#endif
  std::cout<<d.root(r).x<<'\n';
 }
}
