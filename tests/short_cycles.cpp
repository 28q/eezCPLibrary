#include "../fast/graph/ShortCycles.hpp"
#include <cassert>
#include <random>
using E=std::pair<int,int>;
template<int P>struct F{
 int v; F(int x=0):v(x%P){}
 F operator+(F x)const{return F(v+x.v);}
 F operator*(F x)const{return F(int(1LL*v*x.v%P));}
 bool operator==(const F&)const=default;
};
template<class T> using Solver=eez::fast::ShortCycles<T>;
template<class T> using Prof=typename Solver<T>::Profile;
template<class T>
Prof<T> direct(int n,const std::vector<E>&e,const std::vector<T>&v,const std::vector<T>&w,int len){
 std::vector<std::vector<int>> adj(n);
 std::vector<T> edge(n*n),slope(n*n);
 std::vector<unsigned char> seen(n*n);
 for(size_t j=0;j<e.size();++j){auto[a,b]=e[j];if(a==b)continue;if(!seen[a*n+b]){
   adj[a].push_back(b);adj[b].push_back(a);seen[a*n+b]=seen[b*n+a]=1;
  }
  edge[a*n+b]=edge[a*n+b]+w[j];edge[b*n+a]=edge[a*n+b];
 }
 Prof<T> out{T(0),std::vector<T>(n),std::vector<T>(e.size())};
 int order[4]{};
 for(int a=0;a<n;++a){
  order[0]=a;
  auto dfs=[&](auto&& self,int k)->void{
   int prev=order[k-1];
   if(k==len){
    if(prev<=order[1]||!seen[prev*n+a])return;
    T f[8]{},pre[9]{},suf[9]{};
    for(int i=0;i<len;++i){f[i]=v[order[i]];f[len+i]=edge[order[i]*n+order[(i+1)%len]];}
    pre[0]=suf[2*len]=T(1);
    for(int i=0;i<2*len;++i)pre[i+1]=pre[i]*f[i];
    for(int i=2*len;i--;)suf[i]=f[i]*suf[i+1];
    out.total=out.total+pre[2*len];
    for(int i=0;i<len;++i){
     out.vertex[order[i]]=out.vertex[order[i]]+pre[i]*suf[i+1];
     int u=order[i],v0=order[(i+1)%len];if(u>v0)std::swap(u,v0);
     slope[u*n+v0]=slope[u*n+v0]+pre[len+i]*suf[len+i+1];
    }
    return;
   }
   if(k>=4)return;
   for(int b:adj[prev])if(b>a&&(k!=3||b!=order[1])){order[k]=b;self(self,k+1);}
  };
  dfs(dfs,1);
 }
 for(size_t j=0;j<e.size();++j){auto [a,b]=e[j];if(a>b)std::swap(a,b);if(a!=b)out.edge[j]=slope[a*n+b];}
 return out;
}

template<int P> void test(int iterations){
 using T=F<P>;std::mt19937 rng(5787+P);
 for(int t=0;t<iterations;++t){
  int n=rng()%11,m=n?rng()%39:0;
  std::vector<E> e(m);
  std::vector<T> a(n),b(m);
  for(auto& [u,v]:e){u=rng()%n;v=rng()%n;}
  for(auto& x:a)x=T(rng()%7);
  for(auto& x:b)x=T(rng()%7);
  Solver<T> s(n,e);
  auto x=s.triangles(a,b),y=s.quadrangles(a,b);
  const auto u=direct(n,e,a,b,3),v=direct(n,e,a,b,4);
  assert(x.total==u.total&&x.vertex==u.vertex&&x.edge==u.edge);
  assert(y.total==v.total&&y.vertex==v.vertex&&y.edge==v.edge);
 }
}
int main(){
 test<2>(850);test<8>(850);test<998244353>(850);
 int bad=0;
 try{(void)Solver<F<2>>(-1,{});}catch(const std::invalid_argument&){++bad;}
 try{(void)Solver<F<2>>(1,{{0,1}});}catch(const std::out_of_range&){++bad;}
 try{(void)Solver<F<2>>(1,{}).quadrangles({},{});}catch(const std::invalid_argument&){++bad;}
 assert(bad==3);
}
