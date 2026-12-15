#include "../fast/linear-algebra/BlackBoxDeterminant.hpp"
#include <cassert>
#include <random>
using namespace eez::fast::black_box;
struct K{
 int x;static constexpr int m=998244353; explicit K(int s):x(s<0?s+m:s%m){}
 K operator+(K y)const{return K(x+y.x);}K operator-(K y)const{return K(x-y.x);}
 K operator*(K y)const{return K(int(1LL*x*y.x%m));}
 bool operator==(const K&)const=default;
 K inv()const{K r(1),a=*this;for(int k=m-2;k;k>>=1){if(k&1)r=r*a;a=a*a;}return r;}
};
using F=K; using V=std::vector<F>;
struct E{int u,v;F a;};
F gauss(int n,const std::vector<E>&e){
 std::vector<V>a(n,V(n,F(0)));for(auto [u,v,x]:e)a[u][v]=a[u][v]+x;F d(1);
 for(int i=0;i<n;++i){
  int j=i;while(j<n&&a[j][i]==F(0))++j;if(j==n)return F(0);
  if(j!=i){std::swap(a[i],a[j]);d=F(0)-d;}
  d=d*a[i][i];F iv=a[i][i].inv();
  for(int z=i+1;z<n;++z)if(a[z][i]!=F(0)){F c=a[z][i]*iv;for(int k=i+1;k<n;++k)a[z][k]=a[z][k]-c*a[i][k];}
 }
 return d;
}
struct GF2{
 unsigned x;
 GF2(int a):x(unsigned(a)&1){}
 GF2 operator+(GF2 b)const{return GF2(x^b.x);}
 GF2 operator-(GF2 b)const{return GF2(x^b.x);}
 GF2 operator*(GF2 b)const{return GF2(x&b.x);}
 GF2 inv()const{assert(x);return *this;}
 bool operator==(const GF2&)const=default;
};

int main(){
 std::mt19937 rng(49173);
 auto draw=[&]{return F(rng()%K::m);};
 int done=0, singular=0;
 for(int it=0;it<600;++it){
  int n=1+rng()%23;
  std::vector<E> e;
  for(int i=0;i<n;++i)for(int j=0;j<n;++j)
   if(i!=n-1||it%2)e.push_back({i,j,draw()});
  auto apply=[&](const V& a){
   V r(n,F(0));for(auto [u,v,x]:e)r[u]=r[u]+x*a[v];return r;
  };
  auto w=gauss(n,e);auto c=analyze<F>(n,apply,draw,6);
  if(c.status==Status::unknown){assert(!verify(c,apply));continue;}
  ++done;assert(verify(c,apply)&&c.determinant==w);
  if(c.status==Status::invertible){
   V x(n,F(0));for(auto& a:x)a=draw();
   assert(solve(c,apply,apply(x))==x);
   c.determinant=c.determinant+F(1);
   assert(!verify(c,apply));
  }else{
   ++singular;assert(w==F(0)&&apply(c.kernel)==V(n,F(0)));
   c.kernel.assign(n,F(0));assert(!verify(c,apply));
  }
 }
 assert(done>=595&&singular>=298);
 auto id=[](const std::vector<GF2>& x){return x;};
 auto one=[](){return GF2(1);};
 auto c=analyze<GF2>(15,id,one,3);
 assert(c.status==Status::unknown&&!verify(c,id));
 auto empty=analyze<GF2>(0,id,one,0);
 assert(empty.status==Status::invertible&&verify(empty,id)&&solve(empty,id,{}).empty());
 int bad=0;
 try{(void)analyze<GF2>(-1,id,one);}catch(const std::invalid_argument&){++bad;}
 try{(void)analyze<GF2>(2,[](const auto&){return std::vector<GF2>{};},one);}
 catch(const std::invalid_argument&){++bad;}
 assert(bad==2);
}
