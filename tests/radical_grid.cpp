#include "../fast/geometry/RadicalGrid.hpp"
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
void test(R::Box box,const std::vector<R::Row>& rows){
 R r(box,rows);Z count=0,sx=0,sy=0;
 for(auto x=box.xl;x<=box.xr;++x){
  std::optional<std::pair<long long,long long>> col;
  for(auto y=box.yl;y<=box.yr;++y){
   bool good=true;for(auto& row:rows)good &= accept(exact(row.terms,x,y),row.op);
   if(good){++count;sx+=x;sy+=y;if(!col)col={{y,y}};else col->second=y;}
  }
  assert(r.column(x)==col);
 }
 auto a=r.stats();assert(a.count==count&&a.sum_x==sx&&a.sum_y==sy);
}
int main(){
 std::mt19937_64 g(647202);long long rad[]{0,1,2,3,4,6,8,12,24};
 for(int j=0;j<3500;++j){
  R::Box box{-4,5,-6,4};std::vector<R::Row>rows;
  for(int i=g()%6;i--;){
   R::Row row{{},R::Op(g()%5)};
   auto sample=[&]()->long long{return (j%5)?(long long)(g()%19)-9:(long long)g();};
   for(int k=g()%8;k--;)row.terms.push_back({sample(),sample(),sample(),(uint64_t)rad[g()%9]});
   auto c=R::compile(box,row.terms);
   for(long long x=-4;x<=5;++x)for(long long y=-6;y<=4;++y)assert(c.sign(x,y)==exact(row.terms,x,y));
   rows.push_back(row);
  }
  test(box,rows);
 }
 const R::Box full{LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX};
 auto f=R(full,{}).stats();assert(f.count==(Z(1)<<128)&&f.sum_x==-(Z(1)<<127)&&f.sum_y==f.sum_x);
 auto d=R(full,{{{{1,-1,0,2}},R::Op::EQ}}).stats();assert(d.count==(Z(1)<<64)&&d.sum_x==-(Z(1)<<63)&&d.sum_y==d.sum_x);
 auto e=R(full,{{{{1,-1,0,2},{-2,2,0,8},{3,-3,0,2}},R::Op::EQ}}).stats();assert(e.count==f.count);
 long long p=1,q=1;
 for(int j=0;j<48;++j){
  std::vector<R::Term> t{{0,0,p,1},{0,0,-q,2}};
  auto c=R::compile(full,t);assert(c.sign(0,0)==exact(t,0,0));
  if(q>LLONG_MAX/4 || p>LLONG_MAX/4)break;
  const auto pp=p+2*q;q=p+q;p=pp;
 }
 auto fail=[]<class E>(auto fn){try{fn();assert(false);}catch(const E&){}};
 auto c=R::compile({0,1,0,1},{{0,0,1,2}});
 fail.operator()<std::out_of_range>([&]{(void)c.sign(2,0);});
 fail.operator()<std::invalid_argument>([]{(void)R::compile({2,1,0,1},{});});
 fail.operator()<std::length_error>([]{R r({0,1,0,1},{{{{1,1,1,2},{1,1,1,3},{1,1,1,5},{1,1,1,7},{1,1,1,11},{1,1,1,13},{1,1,1,17},{1,1,1,19},{1,1,1,23}},R::Op::LT}});});
 fail.operator()<std::length_error>([]{R r({0,1,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}});});
 std::vector<R::Term> repeat(12,{1,1,1,2});repeat.push_back({-6,-6,-6,8});
 assert(R::compile(full,repeat).bits==0);
 assert(R::compile(full,{{1,1,1,4}}).bits==0);
 std::vector<R::Row> rr(2,R::Row{{{1,1,1,2},{1,0,0,3}},R::Op::LE});
 auto bits=R::compile(full,rr.front().terms).bits;
 assert(bits>0);
 fail.operator()<std::length_error>([&]{R r(full,rr,2*bits-1);});
 (void)R(full,rr,2*bits).stats();
 assert(R({1,0,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}},0).stats().count==0);
 std::cout<<"passed\n";
}
