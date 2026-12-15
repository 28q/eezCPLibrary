#include "../fast/dp/CutwidthDAG.hpp"
#include <array>
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <stdexcept>
#include <vector>
struct Matrix{
 struct T{std::array<unsigned,4>a;T()=delete;explicit T(std::array<unsigned,4>m):a(m){}bool operator==(const T&)const=default;};
 static T zero(){return T({0,0,0,0});}static T one(){return T({1,0,0,1});}
 static T add(const T&x,const T&y){T z=zero();for(int i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return z;}
 static T mul(const T&x,const T&y){T z=zero();for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return z;}
 static T random(std::mt19937&g){auto z=zero();for(auto&i:z.a)i=g()%7;return z;}
};
struct Tropical{
 using T=int;static T zero(){return -1000000;}static T one(){return 0;}
 static T add(T a,T b){return std::max(a,b);}static T mul(T a,T b){return a==zero()||b==zero()?zero():a+b;}
 static T random(std::mt19937&g){int x=int(g()%20)-10;return x==-10?zero():x;}
};
template<class S>void exercise(std::mt19937&g,int cases){
 using D=eez::fast::CutwidthDAG<S>;using T=typename S::T;using E=typename D::Edge;
 for(int q=0;q<cases;++q){
  const int n=1+g()%30,k=g()%10;
  std::map<int,E> arcs;
  std::vector<T> vert(n,S::one()),seed(n,S::zero());
  auto width=[&](){std::vector<int> dif(n);for(const auto&[i,e]:arcs){++dif[e.u];--dif[e.v];}int w=0,b=0;for(int x:dif)b=std::max(b,w+=x);return b;};
  auto pick=[&](){int u=g()%n,v=g()%n;if(u>v)std::swap(u,v);return std::pair{u,v};};
  std::vector<E> init;
  for(int i=0;i<n;++i){
   auto [u,v]=pick();if(u==v)continue; E e{100+i,u,v,S::random(g)};arcs.emplace(e.id,e);
   if(width()>k){arcs.erase(e.id);continue;}init.push_back(e);
  }
  D d(n,k,init);
  auto ref=[&](int source,bool seeds){
   std::vector<T> a(n,S::zero());
   for(int v=0;v<n;++v){
    if(seeds)a[v]=S::add(a[v],seed[v]);
    else if(v==source)a[v]=S::one();
    a[v]=S::mul(a[v],vert[v]);
    for(const auto& [id,e]:arcs)if(e.u==v)a[e.v]=S::add(a[e.v],S::mul(a[v],e.value));
   }
   return a;
  };
  for(int i=0;i<210;++i){
   int v=g()%n, id=int(g()%65)-32;
   auto t=S::random(g);
   switch(g()%9){
    case 0:case 1:{
     auto [u,w]=pick();if(u==w)break;E e{id,u,w,t};
     if(arcs.contains(id)){try{d.insert(e);assert(false);}catch(const std::invalid_argument&){}break;}
     arcs.emplace(id,e);
     if(width()>k){arcs.erase(id);try{d.insert(e);assert(false);}catch(const std::length_error&){}}
     else d.insert(e);
     break;
    }
    case 2:assert(d.erase(id)==(arcs.erase(id)!=0));break;
    case 3:if(!arcs.empty()){
     auto it=arcs.begin();std::advance(it,g()%arcs.size());d.set_edge(it->first,t);it->second.value=t;
    }else{try{d.set_edge(id,t);assert(false);}catch(const std::out_of_range&){}}break;
    case 4:d.set_vertex(v,t);vert[v]=t;break;
    case 5:d.set_seed(v,t);seed[v]=t;break;
    case 6:case 7:{
     bool in=g()&1;int c=0;
     for(auto it=arcs.begin();it!=arcs.end();){if((in?it->second.v:it->second.u)==v){it=arcs.erase(it);++c;}else ++it;}
     assert((in?d.clear_in(v):d.clear_out(v))==c);break;
    }
    default:break;
   }
   assert(d.width()==width());
   int s=g()%n,w=g()%n;
   assert(d.dp(v)==ref(0,true)[v]);
   auto f=ref(s,false);assert(d.paths(s,w)==f[w]&&d.paths(s,s)==f[s]);
  }
 }
}
int main(){
 std::mt19937 g(89651324);
 exercise<Matrix>(g,900);exercise<Tropical>(g,600);
 using D=eez::fast::CutwidthDAG<Tropical>;
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<std::length_error>([]{D d(1,4097);});
 fail.operator()<std::invalid_argument>([]{D d(-1,1);});
 fail.operator()<std::invalid_argument>([]{D d(1,-1);});
 fail.operator()<std::invalid_argument>([]{D d(2,2,{{0,0,1,0},{0,0,1,0}});});
 fail.operator()<std::length_error>([]{D d(3,1,{{0,0,1,0},{1,0,2,0}});});
 fail.operator()<std::invalid_argument>([]{D d(3,2,{{0,2,2,0}});});
 fail.operator()<std::out_of_range>([]{D d(3,2,{{0,2,3,0}});});
 fail.operator()<std::out_of_range>([]{D d(0,0);d.dp(0);});
 {
  D d(15,2,{{-11,0,3,0},{-15,0,3,Tropical::zero()},{2,4,8,3}});
  assert(d.width()==2);
  d.insert({3,4,9,4});assert(d.width()==2);
  fail.operator()<std::length_error>([&]{d.insert({4,2,7,0});});assert(d.width()==2&&!d.erase(4));
  assert(d.erase(-11)&&d.width()==2);
  d.insert({4,2,4,0});assert(d.width()==2);assert(d.clear_in(3)==1&&d.clear_out(4)==2&&d.width()==1);
 }
 {
  D d(7,1,{{INT32_MIN,0,2,5},{INT32_MAX,2,4,8},{-3,4,6,13}});
  assert(d.width()==1&&d.paths(0,6)==26);
  d.set_seed(0,17);assert(d.dp(6)==43);
  fail.operator()<std::invalid_argument>([&]{d.insert({INT32_MIN,5,6,0});});
  fail.operator()<std::length_error>([&]{d.insert({0,1,3,0});});
  assert(!d.erase(0)&&d.dp(6)==43);
  assert(d.erase(INT32_MAX)&&d.dp(6)==Tropical::zero());
  d.insert({INT32_MAX,2,4,9});assert(d.dp(6)==44);
 }
 {
  struct Bare{
   struct T{int i;T()=delete;explicit T(int a):i(a){}};
   static T zero(){return T(0);}static T one(){return T(1);}
   static T add(const T& a,const T& b){return T((a.i+b.i)%11);}
   static T mul(const T& a,const T& b){return T(a.i*b.i%11);}
  };
  eez::fast::CutwidthDAG<Bare> d(5,1);
  d.insert({INT32_MIN,0,2,Bare::T(3)});d.insert({INT32_MAX,2,4,Bare::T(5)});
  d.set_vertex(2,Bare::T(4));d.set_seed(0,Bare::T(2));
  assert(d.paths(0,4).i==5&&d.dp(4).i==10);
 }
 {
  D d(8,2,{{INT32_MIN,0,2,7},{INT32_MAX,3,6,9},{17,4,6,11}});
  d.set_seed(0,5);
  const auto before=d.dp(6);
  fail.operator()<std::length_error>([&]{d.insert_many({{4,2,3,1},{5,2,5,2}});});
  assert(d.width()==2&&d.dp(6)==before&&!d.erase(4)&&!d.erase(5));
  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{4,3,4,2}});});
  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{17,6,7,2}});});
  fail.operator()<std::out_of_range>([&]{d.insert_many({{4,2,3,1},{6,6,8,2}});});
  assert(!d.erase(4)&&d.dp(6)==before);
  d.insert_many({{4,2,3,1},{5,6,7,2}});
  assert(d.paths(0,7)==19&&d.dp(7)==24);
  assert(d.clear_incident(3)==2&&d.dp(7)==Tropical::zero());
  assert(d.clear_incident(3)==0&&!d.erase(4)&&!d.erase(INT32_MAX));
 }
 {
  struct Policy{
   struct V{int x;explicit V(int i):x(i){}};
   int p;
   explicit Policy(int q):p(q){}
   V zero()const{return V(0);}V one()const{return V(1);}
   V add(const V& a,const V& b)const{return V((a.x+b.x)%p);}
   V mul(const V& a,const V& b)const{return V(a.x*b.x%p);}
  };
  using X=eez::fast::CutwidthDAG<Policy>;
  for(int p:{7,11,12}){
   X d(6,2,{},Policy(p));
   d.insert_many({{0,0,3,Policy::V(5)},{1,0,3,Policy::V(6)},{2,3,5,Policy::V(4)}});
   d.set_vertex(0,Policy::V(3));d.set_vertex(3,Policy::V(2));d.set_seed(0,Policy::V(5));
   assert(d.dp(5).x==5*3*11*2*4%p);
   assert(d.paths(0,5).x==3*11*2*4%p);
  }
 }
 {
  for(int trial=0;trial<1000;++trial){
   int len=1+g()%25,cap=g()%8;
   D d(len,cap);
   std::map<int,std::pair<int,int>> ends;
   for(int it=0;it<45;++it){
    std::vector<D::Edge> add;
    std::vector<int> counts(len);
    for(auto [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];
    int next=it*9, batch=g()%10;
    for(int k=0;k<batch;++k){int u=g()%len,v=g()%len;if(u==v)continue;if(u>v)std::swap(u,v);add.push_back({next+k,u,v,1});for(int j=u;j<v;++j)++counts[j];}
    int w=*std::max_element(counts.begin(),counts.end());
    if(w>cap){fail.operator()<std::length_error>([&]{d.insert_many(add);});for(auto e:add)assert(!d.erase(e.id));}
    else{d.insert_many(add);for(auto e:add)ends.emplace(e.id,std::pair{e.u,e.v});assert(d.width()==w);}
    if(g()%3==0){int v=g()%len, removed=0;for(auto k=ends.begin();k!=ends.end();){if(k->second.first==v||k->second.second==v){k=ends.erase(k);++removed;}else ++k;}assert(d.clear_incident(v)==removed);}
    for(int j=0;j<len;++j)counts[j]=0;
    for(auto [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];
    assert(d.width()==*std::max_element(counts.begin(),counts.end()));
   }
  }
 }
 const int n=200000;std::vector<D::Edge>a;
 for(int i=1;i<n;++i)a.push_back({-i,i-1,i,1});
 for(int i=3;i<n;i+=3)a.push_back({i,i-3,i,9});
 D d(n,2,a);assert(d.width()==2&&d.paths(0,n-1)==((n-1)/3)*9+(n-1)%3);
 for(int i=0;i<1000;++i){assert(d.erase(i*3+3));d.insert({i*3+3,i*3,i*3+3,9});}
 std::cout<<"passed\n";
}
