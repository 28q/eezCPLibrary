#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum"
#include "../../fast/data-structure/LazyRectangle.hpp"
#include "../../fast/math/modint998.hpp"
#include <iostream>
#include <utility>
#include <vector>
struct Affine{
 using value_type=modint998;using action_type=std::pair<modint998,modint998>;
 modint998 identity()const{return 0;}
 modint998 combine(modint998 a,modint998 b)const{return a+b;}
 modint998 apply(action_type f,modint998 a,int n)const{return f.first*a+f.second*n;}
 action_type compose(action_type newer,action_type older)const{return {newer.first*older.first,newer.first*older.second+newer.second};}
};
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n,q;if(!(std::cin>>n>>q))return 0;
 using D=eez::fast::LazyRectangle<Affine,int>;
 std::vector<D::Point> a;for(int i=0;i<n;i++){int x,y,w;std::cin>>x>>y>>w;a.push_back({x,y,w});}
 D d(a,Affine{});
 while(q--){
   int t;std::cin>>t;
   if(t==0){int x,y,w;std::cin>>x>>y>>w;d.append(x,y,w);}
   if(t==1){int x,w;std::cin>>x>>w;d.set(x,w);}
   if(t==2){int x,y,z,w;std::cin>>x>>y>>z>>w;std::cout<<d.fold(x,y,z-1,w-1).val()<<'\n';}
   if(t==3){int x,y,z,w,a,b;std::cin>>x>>y>>z>>w>>a>>b;d.apply(x,y,z-1,w-1,{a,b});}
 }
}
