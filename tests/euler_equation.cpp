#include "../fast/fps/EulerEquation.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
using namespace std;
template<int p>struct Z{
 int x;Z()=delete;Z(int a):x((a%p+p)%p){}
 Z operator+(Z b)const{return x+b.x;}Z operator-(Z b)const{return x-b.x;}Z operator*(Z b)const{return x*b.x;}
 bool operator==(Z b)const{return x==b.x;}
 Z inv()const{assert(x);for(int j=1;j<p;++j)if(j*x%p==1)return j;abort();}
};
template<class F>using V=vector<F>;
template<class F>using M=vector<V<F>>;
template<class F>int dense_rank(M<F> a,int n){
 int m=a.size(),r=0;
 for(int j=0;j<n&&r<m;++j){
  int i=r;while(i<m&&a[i][j]==F(0))++i;if(i==m)continue;swap(a[r],a[i]);
  auto w=a[r][j].inv();for(i=r+1;i<m;++i){auto s=a[i][j]*w;for(int k=j;k<n;++k)a[i][k]=a[i][k]-a[r][k]*s;}++r;
 }return r;
}
template<class F>V<F> mul(const M<F>&a,const V<F>& b){
 V<F> c(a.size(),F(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i]=c[i]+a[i][j]*b[j];return c;
}
template<class F>void check(const vector<typename eez::fast::EulerEquation<F>::Term>& terms,V<F> b,const vector<typename eez::fast::EulerEquation<F>::Pin>& pins){
 using E=eez::fast::EulerEquation<F>;int n=b.size(),m=n+pins.size();
 M<F>a(m,V<F>(n,F(0)));vector<bool> pinned(n);
 for(const auto&[d,p]:terms)for(int j=0;d<n&&j<n-d;++j){
  F v(0),pow(1);for(F f:p){v=v+f*pow;pow=pow*F(j);}a[j+d][j]=a[j+d][j]+v;
 }
 for(size_t j=0;j<pins.size();++j){const auto&[i,v]=pins[j];a[n+j][i]=F(1);b.push_back(v);pinned[i]=true;}
 int cap=0;for(int i=0;i<n;++i)if(!pinned[i]&&a[i][i]==F(0))++cap;
 auto aug=a;for(int i=0;i<m;++i)aug[i].push_back(b[i]);
 int ra=dense_rank(a,n),rb=dense_rank(aug,n+1);
 auto z=E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap);
 assert(z.feasible==(ra==rb));
 if(z.feasible){
  assert(z.particular.size()==size_t(n)&&mul(a,z.particular)==b&&z.kernel.size()==size_t(n-ra)&&z.obstruction.empty());
  for(const auto& x:z.kernel)assert(x.size()==size_t(n)&&mul(a,x)==V<F>(m,F(0)));
  assert(dense_rank(z.kernel,n)==n-ra);
 }else{
  assert(z.particular.empty()&&z.kernel.empty()&&z.obstruction.size()==size_t(m));
  V<F>w(n,F(0));F wb(0);
  for(int i=0;i<m;++i){for(int j=0;j<n;++j)w[j]=w[j]+z.obstruction[i]*a[i][j];wb=wb+z.obstruction[i]*b[i];}
  assert(w==V<F>(n,F(0))&&!(wb==F(0)));
 }
 if(cap){try{(void)E::solve(terms,V<F>(b.begin(),b.begin()+n),pins,cap-1);assert(false);}catch(const length_error&){}}
}
template<int p>void series(mt19937&g){
 using F=Z<p>;using E=eez::fast::EulerEquation<F>;
 for(int q=0;q<2000;++q){
  int n=g()%31,k=g()%11;vector<typename E::Term>ts;
  if(q%3==0)ts.push_back({0,{F(0),F(1)}});
  for(int i=0;i<k;++i){
   int d=q%4?g()%(n+4):n+1;V<F> f(g()%8,F(0));for(F& x:f)x=F(g()%p);ts.push_back({d,f});
  }
  V<F> b(n,F(0)),hyp(n,F(0));vector<typename E::Pin> ps;for(F& x:hyp)x=F(g()%p);
  if(q%2==0){
   for(const auto& [d,poly]:ts)for(int i=d;i<n;++i){F v(0);for(auto a=poly.rbegin();a!=poly.rend();++a)v=v*F(i-d)+*a;b[i]=b[i]+v*hyp[i-d];}
  }else for(F& x:b)x=F(g()%p);
  if(n)for(int i=g()%8;i>0;--i){int j=g()%n;ps.push_back({j,q%2==0?hyp[j]:F(g()%p)});}
  check<F>(ts,b,ps);
 }
 for(int j=0;j<60;++j){int n=45+j;V<F>b(n,F(0));vector<typename E::Pin> ps;for(int i=0;i<n;i+=2)ps.push_back({i,F(0)});if(j%2)ps.push_back({0,F(1)});check<F>({{0,{F(0),F(1)}},{2,{F(0),F(0),F(1)}}},b,ps);}
}
int main(){
 mt19937 g(5846351);
 series<2>(g);series<3>(g);series<11>(g);
 using F=Z<3>;using E=eez::fast::EulerEquation<F>;
 auto fail=[]<class Err>(auto f){try{f();assert(false);}catch(const Err&){}};
 fail.operator()<invalid_argument>([]{(void)E::solve({}, {}, {}, -1);});
 fail.operator()<invalid_argument>([]{(void)E::solve({{-1,{F(1)}}}, {F(0)});});
 fail.operator()<out_of_range>([]{(void)E::solve({}, {F(0)},{{1,F(0)}});});
 cout<<"passed\n";
}
