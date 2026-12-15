#include "../fast/fps/PrimePolynomial.hpp"
#include <cassert>
#include <map>
#include <random>
using S=eez::fast::PrimePolynomial;using V=S::Poly;
V mul(const V&a,const V&b,int p){
 V c(a.size()+b.size()-1);
 for(int i=0;i<int(a.size());++i)for(int j=0;j<int(b.size());++j)c[i+j]=(c[i+j]+1LL*a[i]*b[j])%p;
 return c;
}
std::pair<V,bool> div(V a,const V& b,int p){
 if(a.size()<b.size())return {V{},false};
 int s=int(a.size()-b.size());V q(s+1);
 for(int i=s;i>=0;--i){
  int c=q[i]=a[i+b.size()-1];
  if(c)for(size_t j=0;j<b.size();++j){auto v=(a[i+j]-1LL*c*b[j])%p;a[i+j]=v<0?v+p:v;}
 }
 for(int x:a)if(x)return {V{},false};
 return {q,true};
}
std::map<V,int> brute(V a,int p){
 std::map<V,int> out;
 for(int d=1;2*d<=int(a.size())-1;++d){
  int num=1;for(int i=0;i<d;++i)num*=p;
  V f(d+1);f.back()=1;
  for(int id=0;id<num&&2*d<=int(a.size())-1;++id){
   for(int z=id,j=0;j<d;++j,z/=p)f[j]=z%p;
   for(;;){auto [q,ok]=div(a,f,p);if(!ok)break;++out[f];a=std::move(q);}
  }
 }
 if(a.size()>1)++out[a];
 return out;
}

int main(){
 std::mt19937_64 rng(56137);
 for(int tc=0;tc<1500;++tc){
  int p=tc%3==0?2:tc%3==1?3:5,n=rng()%11;
  V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;
  S s(p);auto z=s.factor(a,rng(),128);
  assert(z&&s.verify(a,*z));
  std::map<V,int> observed;
  for(const auto& f:*z)assert(observed.emplace(f.factor,f.multiplicity).second);
  auto expected=brute(a,p);assert(observed==expected);
  assert(s.irreducible(a)==(expected.size()==1&&expected.begin()->second==1));
  if(!z->empty()){
   ++z->front().multiplicity;assert(!s.verify(a,*z));
  }
 }
 for(int p:{257,998244353,2147483647}){
  S s(p);
  for(int tc=0;tc<18;++tc){
   int n=24+rng()%31;
   V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;
   auto z=s.factor(a,rng(),128);assert(z&&s.verify(a,*z));
   V prod{1};
   for(const auto& y:*z)for(int j=0;j<y.multiplicity;++j)prod=mul(prod,y.factor,p);
   assert(prod==a);
  }
 }
 S two(2);V f(2049);f[0]=f[2048]=1;
 auto z=two.factor(f);assert(z&&z->size()==1&&z->front().factor==V({1,1})&&z->front().multiplicity==2048);
 S five(5);assert(!five.factor({4,0,1},17,0));assert(five.factor({1},17,0)->empty());
 int bad=0;
 try{(void)S(21);}catch(const std::invalid_argument&){++bad;}
 try{(void)five.factor({0,2});}catch(const std::invalid_argument&){++bad;}
 try{(void)five.factor({1},17,-1);}catch(const std::invalid_argument&){++bad;}
 assert(bad==3);
}
