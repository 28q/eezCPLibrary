#include "../fast/dp/HierarchicalDAG.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
struct Mat{
 struct T{std::array<int,4>a;T()=delete;explicit T(std::array<int,4>b):a(b){}};
 T zero()const{return T({0,0,0,0});}
 T add(const T&x,const T&y)const{T z=zero();for(int i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return z;}
 T mul(const T&x,const T&y)const{T z=zero();for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return z;}
 T sample(std::mt19937&g)const{auto z=zero();for(int&i:z.a)i=g()%7;return z;}
 bool eq(T x,T y)const{return x.a==y.a;}
};
struct Max{
 using T=int;int minus=-10000000;
 T zero()const{return minus;}T add(T x,T y)const{return std::max(x,y);}T mul(T x,T y)const{return x==minus||y==minus?minus:x+y;}
 T sample(std::mt19937&g)const{int x=g()%20;return x==0?minus:x-10;}
 bool eq(T x,T y)const{return x==y;}
};
template<class S>void tests(std::mt19937&g,S op,int runs){
 using D=eez::fast::HierarchicalDAG<S>;using V=typename D::Vertex;using T=decltype(op.zero());
 for(int trial=0;trial<runs;++trial){
  int n=1+g()%23,k=1+g()%4;
  auto gen=[&](int a){std::vector<T>x;while(a--)x.push_back(op.sample(g));return x;};
  std::vector<V> v;for(int i=0;i<n;++i)v.push_back({gen(k),gen(k),op.sample(g),op.sample(g)});
  std::vector<std::vector<T>> a;for(int i=1;i<n;++i)a.push_back(gen(k*k));
  std::vector<int> pr,rank(n-1);if(trial%2)for(int i=1;i<n;++i)pr.push_back(int(g()%7)-3);
  auto build=[&](auto&&self,int l,int r,int depth)->int{
   if(l==r)return depth;
   int p=(l+r)/2;
   if(!pr.empty())p=std::min_element(pr.begin()+l,pr.begin()+r)-pr.begin();
   rank[p]=depth;
   return std::max(self(self,l,p,depth+1),self(self,p+1,r,depth+1));
  };
  D d(k,v,a,pr,op);assert(d.height()==build(build,0,n-1,0));
  auto calc=[&](int s,int t,bool seed){
   if(s>t)return op.zero();
   std::vector<T>x(n,op.zero());
   for(int i=s;i<=t;++i){
    if(seed)x[i]=op.add(x[i],v[i].seed);else if(i==s)x[i]=v[s].weight;
    if(seed||i!=s)x[i]=op.mul(x[i],v[i].weight);
    for(int j=i+1;j<=t;++j){
     int p=std::min_element(rank.begin()+i,rank.begin()+j)-rank.begin();
     T e=op.zero();for(int c=0;c<k;++c)for(int f=0;f<k;++f)e=op.add(e,op.mul(op.mul(v[i].outgoing[c],a[p][c*k+f]),v[j].incoming[f]));
     x[j]=op.add(x[j],op.mul(x[i],e));
    }
   }
   return x[t];
  };
  for(int i=0;i<110;++i){
   int w=g()%n,p=n>1?g()%(n-1):0;
   switch(g()%9){
    case 0:v[w].incoming=gen(k);d.set_in(w,v[w].incoming);break;
    case 1:v[w].outgoing=gen(k);d.set_out(w,v[w].outgoing);break;
    case 2:v[w].weight=op.sample(g);d.set_weight(w,v[w].weight);break;
    case 3:v[w].seed=op.sample(g);d.set_seed(w,v[w].seed);break;
    case 4:if(n>1){a[p]=gen(k*k);d.set_gate(p,a[p]);}break;
    case 5:v[w].incoming.assign(k,op.zero());d.clear_in(w);break;
    case 6:v[w].outgoing.assign(k,op.zero());d.clear_out(w);break;
    case 7:v[w].incoming.assign(k,op.zero());v[w].outgoing.assign(k,op.zero());d.clear_incident(w);break;
    default:break;
   }
   int s=g()%n,t=g()%n;assert(op.eq(d.paths(s,t),calc(s,t,false)));assert(op.eq(d.dp(t),calc(0,t,true)));
  }
 }
}
void errors(){using D=eez::fast::HierarchicalDAG<Max>; D e(1,{},{}); assert(e.height()==0); auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&) {}}; fail.operator()<std::out_of_range>([&]{e.dp(0);}); fail.operator()<std::invalid_argument>([]{D d(0,{},{});}); fail.operator()<std::invalid_argument>([]{D d(1025,{},{});}); D d(1,{{{0},{0},1,2},{{0},{0},3,4}},{{5}}); assert(d.paths(0,1)==9); d.clear_in(1); assert(d.paths(0,1)==Max{}.zero()); d.set_in(1,{0});assert(d.paths(0,1)==9); fail.operator()<std::out_of_range>([&]{d.set_gate(1,{0});}); fail.operator()<std::invalid_argument>([&]{d.set_gate(0,{});}); fail.operator()<std::invalid_argument>([&]{d.set_out(1,{0,0});}); fail.operator()<std::out_of_range>([&]{d.clear_incident(-1);}); assert(d.paths(0,1)==9);}
int main(){errors();
 std::mt19937 g(785453);tests(g,Mat{},850);tests(g,Max{},550);
 using D=eez::fast::HierarchicalDAG<Max>;int n=100000;
 std::vector<D::Vertex> v(n,D::Vertex{{0},{0},0,-10000000});v[0].seed=0;
 std::vector<std::vector<int>> a(n-1,std::vector<int>{1});std::vector<int> p(n-1);
 D d(1,v,a,p,Max{});
 assert(d.height()==n-1&&d.dp(n-1)==n-1&&d.paths(0,n-1)==n-1);
 d.clear_incident(n/2);assert(d.dp(n-1)==n-2);d.set_in(n/2,{0});d.set_out(n/2,{0});assert(d.dp(n-1)==n-1);
 std::cout<<"passed\n";
}
