#include "../fast/geometry/RadicalClassifier.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using R=eez::fast::RadicalGrid;using Z=boost::multiprecision::cpp_int;
int s(const Z&a){return (a>0)-(a<0);}
int quad(Z a,Z b){if(!a||!b||s(a)==s(b))return a?s(a):s(b);return s(a)*s(a*a-2*b*b);}
int sign(std::array<Z,4> z){
 auto [a,b,c,d]=z;int x=quad(a,b),y=quad(c,d);
 if(!x||!y||x==y)return x?x:y;
 return x*quad(a*a+2*b*b-3*(c*c+2*d*d),2*a*b-6*c*d);
}
int exact(const std::vector<R::Term>&t,long long x,long long y){
 std::array<Z,4>a{};
 for(auto e:t){
  Z w=Z(e.a)*x+Z(e.b)*y+e.c;
  switch(e.d){case 0:break;case 1:a[0]+=w;break;case 4:a[0]+=2*w;break;case 2:a[1]+=w;break;case 8:a[1]+=2*w;break;case 3:a[2]+=w;break;case 12:a[2]+=2*w;break;case 6:a[3]+=w;break;case 24:a[3]+=2*w;break;default:assert(false);}
 }
 return sign(a);
}
bool accept(int k,R::Op o){switch(o){case R::Op::LE:return k<=0;case R::Op::LT:return k<0;case R::Op::EQ:return !k;case R::Op::GE:return k>=0;case R::Op::GT:return k>0;}assert(false);return false;}
using C=eez::fast::RadicalClassifier;
template<class F>void test(R::Box b,const std::vector<R::Row>&rows,int labels,F classify){
 auto got=C::aggregate(b,rows,labels,classify);std::vector<C::Stats>want(labels);
 for(long long x=b.xl;x<=b.xr;++x)for(long long y=b.yl;y<=b.yr;++y){
  C::Bits z;for(auto& r:rows)z.push_back(accept(exact(r.terms,x,y),r.op));
  auto& a=want[classify(z)];++a.count;a.sum_x+=x;a.sum_y+=y;
 }
 assert(got.size()==want.size());for(int j=0;j<labels;++j){auto a=got[j],e=want[j];assert(a.count==e.count&&a.sum_x==e.sum_x&&a.sum_y==e.sum_y);}
 auto all=[](const C::Bits& b){for(auto x:b)if(!x)return 0;return 1;};
 auto a=C::aggregate(b,rows,2,all)[1],u=R(b,rows).stats();
 assert(a.count==u.count&&a.sum_x==u.sum_x&&a.sum_y==u.sum_y);
}
int main(){
 std::mt19937_64 g(6398171);uint64_t rad[]{0,1,2,3,4,6,8,12,24};
 for(int trial=0;trial<2500;++trial){
  int k=g()%9,l=1+g()%13;
  std::vector<R::Row> rows;
  for(int i=0;i<k;++i){
   R::Row r{{},R::Op(g()%5)};
   if(i&&trial%3==0){r.terms=rows[g()%i].terms;if(g()%2)for(auto&t:r.terms)t.a=-t.a,t.b=-t.b,t.c=-t.c;}
   else for(int j=g()%7;j--;){auto v=[&]{return (long long)(g()%17)-8;};auto a=trial%9==0?0:v(),b=trial%7==0?0:v();r.terms.push_back({a,b,v(),rad[g()%9]});}
   rows.push_back(r);
  }
  std::vector<int> t(1<<k);for(auto&x:t)x=g()%l;
  test({-6,5,-5,6},rows,l,[&](const C::Bits& b){int i=0;for(auto x:b)i=2*i+x;return t[i];});
 }
 auto injective=[](const C::Bits& b){int r=0;for(auto x:b)r=2*r+x;return r;};
 test({-15,20,-10,13},{{{{0,3,-1,1}},R::Op::LE},{{{0,3,-2,1}},R::Op::LE}},4,injective);
 test({-15,20,-10,13},{{{{1,-1,0,6}},R::Op::EQ},{{{-1,1,0,6}},R::Op::EQ},{{{1,-1,0,6}},R::Op::LT}},8,injective);
 const R::Box full{LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX};
 auto bit=[](const C::Bits& b){return int(b[0]);};
 auto a=C::aggregate(full,{{{{1,0,0,2}},R::Op::LT}},2,bit);
 Z m=Z(1)<<63;
 for(auto z:a)assert(z.count==(Z(1)<<127)&&z.sum_y==-(Z(1)<<126));
 assert(a[1].sum_x==-(m+1)*m*m&&a[0].sum_x==(m-1)*m*m);
 auto diagonal=C::aggregate(full,{{{{1,-1,0,3}},R::Op::EQ}},2,bit);
 assert(diagonal[1].count==(Z(1)<<64)&&diagonal[1].sum_x==-m&&diagonal[1].sum_y==-m);
 auto empty=C::aggregate({1,0,0,1},std::vector<R::Row>(1025),1,[](const C::Bits&){assert(false);return 0;},0);
 assert(empty[0].count==0);
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<std::invalid_argument>([]{(void)C::aggregate({1,0,1,0},{},0,[](const C::Bits&){return 0;});});
 fail.operator()<std::invalid_argument>([]{(void)C::aggregate({1,0,1,0},{},65537,[](const C::Bits&){return 0;});});
 fail.operator()<std::out_of_range>([&]{(void)C::aggregate(full,{},1,[](const C::Bits&){return 1;});});
 fail.operator()<std::length_error>([&]{(void)C::aggregate(full,std::vector<R::Row>(1025),1,[](const C::Bits&){return 0;});});
 fail.operator()<std::length_error>([&]{(void)C::aggregate(full,{{{{1,1,1,2}},R::Op::LE}},2,bit,0);});
 std::cout<<"passed\n";
}
