#include "../fast/graph/ForestPartition.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
template<int P>struct F{
 int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return i;std::abort();}
};
template<int P>void test(std::mt19937& g){
 using Z=F<P>;using D=eez::fast::ForestPartition<Z>;using Edge=typename D::Edge;using Change=typename D::Change;
 for(int trial=0;trial<2500;++trial){
  int n=g()%6,m=g()%13; bool dir=trial%2;
  std::vector<Edge> e;for(int i=0;i<m;++i)e.push_back({int(g()%(n+1)),int(g()%(n+1)),Z(g()%P)});
  D d(n,e,dir?D::Mode::directed:D::Mode::undirected);
  std::vector<int> masks;
  for(int mask=0;mask<(1<<m);++mask)if(__builtin_popcount(unsigned(mask))==n){
   std::vector<int> p(n+1,-1);
   auto root=[&](int x){while(p[x]>=0)x=p[x];return x;};
   bool ok=true;
   for(int i=0;i<m&&ok;++i)if(mask>>i&1){auto [u,v,w]=e[i];(void)w;if(dir){if(u==n||p[u]>=0)ok=false;else p[u]=v;}else{u=root(u);v=root(v);if(u==v)ok=false;else p[u]=v;}}
   if(dir)for(int i=0;i<n&&ok;++i){int x=i,k=0;while(x>=0&&x!=n&&k<=n)x=p[x],++k;ok=x==n;}
   if(ok)masks.push_back(mask);
  }
  auto sum=[&](int keep,int drop,int ban,const std::vector<Z>& w){
   Z a(0);for(int mask:masks)if((mask&keep)==keep&&!(mask&ban)){Z z(1);for(int j=0;j<m;++j)if((mask>>j&1)&&!(drop>>j&1))z=z*w[j];a=a+z;}return a;
  };
  std::vector<Z>w; for(auto z:e)w.push_back(z.weight);
  assert(d.total()==sum(0,0,0,w));
  for(int j=0;j<m;++j)assert(d.derivative(j)==sum(1<<j,1<<j,0,w));
  for(int i=0;i<14;++i){
   std::vector<int>a,b;int required=0,ban=0;std::vector<Change> ch;auto w2=w;
   for(int j=0;j<m;++j){if(g()%6==0){a.push_back(j);required|=1<<j;}if(g()%6==0){b.push_back(j);ban|=1<<j;}if(g()%5==0){w2[j]=Z(g()%P);ch.push_back({j,w2[j]});}}
   assert(d.mixed(a,ch)==sum(required,required,0,w2));
   if(!a.empty()){a.push_back(a.front());assert(d.mixed(a,ch)==Z(0));}
   if(!b.empty())b.push_back(b.front());
   assert(d.constrained(a,b)==sum(required,0,ban,w));
  }
 }
}
void boundaries(){
 using D=eez::fast::ForestPartition<F<3>>;using Z=F<3>;
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 D empty(0,{{0,0,Z(2)}});assert(empty.total()==Z(1)&&empty.derivative(0)==Z(0)&&empty.mixed({0})==Z(0));
 D d(2,{{0,1,Z(2)},{1,2,Z(2)},{0,2,Z(0)}},D::Mode::directed,0);
 assert(d.total()==Z(1)&&d.derivative(0)==Z(2)&&d.derivative(2)==Z(2));
 assert(d.mixed({0,1,2})==Z(0)&&d.constrained({0},{0})==Z(0));
 fail.operator()<std::length_error>([&]{d.mixed({0});});
 fail.operator()<std::out_of_range>([&]{d.derivative(-1);});
 fail.operator()<std::invalid_argument>([&]{d.mixed({0,0},{{1,Z(1)},{1,Z(2)}});});
 fail.operator()<std::invalid_argument>([]{D d(1,{},static_cast<D::Mode>(100));});
 fail.operator()<std::invalid_argument>([]{D d(1,{},D::Mode::directed,2);});
 fail.operator()<std::out_of_range>([]{D d(1,{{1,2,Z(0)}});});
}
int main(){boundaries();std::mt19937 g(740481);test<2>(g);test<3>(g);test<11>(g);std::cout<<"passed\n";}
