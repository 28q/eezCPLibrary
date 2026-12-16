#include "../fast/graph/CliqueCircuit.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>
using namespace std;
using eez::fast::CliqueCircuit;
using Edge=pair<int,int>;
struct Ring{
 struct T{unsigned x;T()=delete;explicit T(unsigned a):x(a){}};
 unsigned m;T zero()const{return T(0);}T one()const{return T(1);}
 T add(const T& a,const T&b)const{return T((a.x+b.x)%m);}
 T mul(const T& a,const T&b)const{return T(a.x*b.x%m);}
};
int deg(int n,const vector<uint32_t>& adj){
 uint32_t s=(1u<<n)-1;int ans=0;
 while(s){
  int k=-1,v=n+1;for(int j=0;j<n;++j)if(s>>j&1u){int dv=__builtin_popcount(s&adj[j]);if(dv<v)v=dv,k=j;}
  s^=1u<<k;ans=max(ans,v);
 }return ans;
}
void test(int n,const vector<Edge>& e,const vector<Ring::T>& w,unsigned p){
 Ring op{p};CliqueCircuit d(n,e);
 vector<uint32_t> adj(n);for(auto [a,b]:e)if(a!=b){adj[a]|=1u<<b;adj[b]|=1u<<a;}
 assert(d.degeneracy()==deg(n,adj)&&d.nodes()>=static_cast<size_t>(n));
 set<uint32_t> masks;
 vector<unsigned> gradient(n);unsigned total=0;
 for(uint32_t s=1;s<(1u<<n);++s){
  bool ok=true;
  for(int i=0;i<n;++i)if(s>>i&1u){if((adj[i]|(1u<<i))!=(adj[i]|s))ok=false;}
  if(!ok)continue;
  masks.insert(s);unsigned a=1;
  for(int i=0;i<n;++i)if(s>>i&1u)a=a*w[i].x%p;
  total=(total+a)%p;
  for(int j=0;j<n;++j)if(s>>j&1u){
   a=1;for(int i=0;i<n;++i)if(i!=j&&(s>>i&1u))a=a*w[i].x%p;gradient[j]=(gradient[j]+a)%p;
  }
 }
 auto a=d.profile(w,op);assert(a.total.x==total&&a.gradient.size()==size_t(n));
 for(int i=0;i<n;++i)assert(a.gradient[i].x==gradient[i]);
 auto cnt=masks.size();assert(d.count()==cnt&&!d.kth(cnt)&&!d.kth(UINT64_MAX));
 for(size_t k=0;k<cnt;++k){
  auto v=d.kth(k);assert(v&&!v->empty()&&is_sorted(v->begin(),v->end()));
  uint32_t s=0;for(int x:*v){assert(0<=x&&x<n&&!(s>>x&1u));s|=1u<<x;}
  assert(masks.erase(s)==1);
 }
}
int main(){
 mt19937_64 g(765138);
 for(int n=0;n<=5;++n){
  int m=n*(n-1)/2;
  for(int s=0;s<(1<<m);++s){vector<Edge>e;int k=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(s>>k++&1)e.emplace_back(j,i);
   vector<Ring::T>w;for(int i=0;i<n;++i)w.emplace_back(g()%6);test(n,e,w,6);}
 }
 for(int q=0;q<2950;++q){
  int n=g()%13;vector<Edge>e;unsigned p=q%3?6:2;auto prob=g()%101;vector<Ring::T>w;
  for(int i=0;i<n;++i){w.emplace_back(g()%p);for(int j=0;j<=i;++j)if(g()%100<prob){e.emplace_back(i,j);if(g()%3==0)e.emplace_back(j,i);}}
  shuffle(e.begin(),e.end(),g);test(n,e,w,p);
 }
 auto complete=[](int n,int blocks){vector<Edge>e;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(i%blocks!=j%blocks)e.emplace_back(i,j);return e;};
 auto pw=[](unsigned a,int k){unsigned r=1;while(k--)r=r*a%97;return r;};
 for(int n:{64,65}){
  CliqueCircuit c(n,complete(n,n));assert(c.degeneracy()==n-1);
  auto cap=static_cast<__uint128_t>(1)<<64;
  assert(c.count()==(n==64?cap-1:cap));
  assert(bool(c.kth(UINT64_MAX))==(n==65));assert(c.kth(UINT64_MAX-1));
  set<vector<int>> seen;
  for(int i=0;i<2222;++i){auto a=c.kth(g());assert(a&&seen.insert(*a).second);}
  auto a=c.profile(vector<Ring::T>(n,Ring::T(2)),Ring{97});
  assert(a.total.x==(pw(3,n)+96)%97);for(auto y:a.gradient)assert(y.x==pw(3,n-1));
 }
 {
  int n=64,k=16;CliqueCircuit c(n,complete(n,k));
  auto count=[](){uint64_t r=1;for(int i=0;i<16;++i)r*=5;return r-1;}();assert(c.count()==count&&c.degeneracy()==60);
 }
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<length_error>([&]{CliqueCircuit c(66,complete(66,66));});
 fail.operator()<length_error>([]{CliqueCircuit c(1,{},0);});
 fail.operator()<invalid_argument>([]{CliqueCircuit c(-1,{});});
 fail.operator()<out_of_range>([]{CliqueCircuit c(1,{{0,1}});});
 fail.operator()<invalid_argument>([]{CliqueCircuit c(1,{});(void)c.profile(vector<Ring::T>{},Ring{11});});
 cout<<"passed\n";
}
