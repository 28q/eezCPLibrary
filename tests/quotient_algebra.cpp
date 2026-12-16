#include "../fast/math/QuotientAlgebra.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>
using namespace std;using eez::fast::QuotientAlgebra;
struct R{
 array<int,4>a;R()=delete;R(int d):a{d,0,0,d}{}explicit R(array<int,4> b):a(b){}
 R operator+(const R& b)const{R r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]+b.a[i])%6;return r;}
 R operator-(const R& b)const{R r(0);for(int i=0;i<4;++i)r.a[i]=(a[i]-b.a[i]+6)%6;return r;}
 R operator*(const R& b)const{R r(0);for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)r.a[i*2+j]=(r.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%6;return r;}
 bool operator==(const R&)const=default;
};
using V=vector<R>;
V conv(const V&a,const V&b){
 int n=a.size()-1;V v(n+1,R(0));
 for(int i=1;i<=n;++i)for(int j=1;j<=n/i;++j)v[i*j]=v[i*j]+a[i]*b[j];
 return v;
}
V prefix(const V& a,const QuotientAlgebra<R>& q){
 V s(a.size(),R(0));for(size_t i=1;i<a.size();++i)s[i]=s[i-1]+a[i];
 V p;for(int i=0;i<q.size();++i)p.push_back(s[q.point(i)]);return p;
}
void test(mt19937& g,int n){
 QuotientAlgebra<R> q(n);
 set<uint64_t> vals;for(int i=1;i<=n;++i)vals.insert(n/i);
 assert((int)vals.size()==q.size());
 int idx=0;for(auto x:vals){assert(q.point(idx)==x&&q.index(x)==idx);++idx;}
 V a(n+1,R(0)),b(n+1,R(0)),h(n+1,R(0));for(auto* v:{&a,&b,&h})for(int j=1;j<=n;++j)for(int i=0;i<4;++i)(*v)[j].a[i]=g()%6;
 R unit(0);
 switch(g()%3){
  case 0:a[1]=R(1);unit=R(1);break;
  case 1:a[1]=R({1,2,0,1});unit=R({1,4,0,1});break;
  default:a[1]=R({0,1,5,0});unit=R({0,5,1,0});break;
 }
 auto A=prefix(a,q),B=prefix(b,q),H=prefix(h,q);
 auto AB=prefix(conv(a,b),q),BA=prefix(conv(b,a),q);
 assert(q.product(A,B)==AB&&q.product(B,A)==BA);
 assert(q.solve_left(A,AB,unit)==B&&q.solve_right(A,BA,unit)==B);
 assert(q.product(A,q.solve_left(A,H,unit))==H&&q.product(q.solve_right(A,H,unit),A)==H);
 V id(q.size(),R(1)),I=q.inverse(A,unit);
 assert(q.product(A,I)==id&&q.product(I,A)==id);
 V check(n+1,R(0));check[1]=unit;
 for(int i=2;i<=n;++i){
  R s(0);for(int j=2;j<=i;++j)if(i%j==0)s=s+a[j]*check[i/j];
  check[i]=R(0)-unit*s;
 }
 assert(I==prefix(check,q));
}
int main(){
 mt19937 g(628719);
 for(int n=1;n<=310;++n)test(g,n);
 for(int i=0;i<1520;++i)test(g,1+g()%400);
 for(int n:{999,1000,1023,1024,1025,4225})test(g,n);
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<invalid_argument>([]{QuotientAlgebra<R> q(0);});
 fail.operator()<length_error>([]{QuotientAlgebra<R> q(uint64_t(1)<<42);});
 QuotientAlgebra<R> q(39);V a(q.size(),R(1));
 fail.operator()<out_of_range>([&]{q.point(-1);});fail.operator()<out_of_range>([&]{q.point(q.size());});
 fail.operator()<out_of_range>([&]{q.index(0);});fail.operator()<out_of_range>([&]{q.index(10);});
 fail.operator()<invalid_argument>([&]{q.product(a,{});});fail.operator()<invalid_argument>([&]{q.inverse(a,R(0));});
 a[0]=R(2);fail.operator()<invalid_argument>([&]{q.solve_left(a,a,R(2));});
 cout<<"passed\n";
}
