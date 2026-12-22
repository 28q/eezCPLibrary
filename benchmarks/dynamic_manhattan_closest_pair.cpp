#include "../fast/geometry/DynamicManhattanClosestPair.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <string_view>
#include <tuple>
#include <vector>
using namespace eez::fast;
using P=DynamicManhattanPoint;
using Pair=DynamicManhattanPair;
using M=DynamicManhattanMethod;
using I=std::int64_t;
using W=__int128_t;
using Clock=std::chrono::steady_clock;
static double med(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}
static double ms(Clock::time_point a){return std::chrono::duration<double,std::milli>(Clock::now()-a).count();}
static Pair eval(const std::vector<P>& p,int i,int j){W a=W(p[i].x)-p[j].x,b=W(p[i].y)-p[j].y;return {(a<0?-a:a)+(b<0?-b:b)+W(p[i].offset)+p[j].offset,i,j};}
static std::vector<std::optional<Pair>> brute(int t,const std::vector<P>& p,bool color){
 std::vector<std::optional<Pair>> a(t);
 for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j){
  if(color&&p[i].color==p[j].color)continue;
  auto v=eval(p,i,j);
  for(int k=std::max(p[i].begin,p[j].begin);k<std::min(p[i].end,p[j].end);++k)
   if(!a[k]||std::tie(v.score,v.first,v.second)<std::tie(a[k]->score,a[k]->first,a[k]->second))a[k]=v;
 }
 return a;
}
static void check(){
 std::mt19937_64 r(9175831);int total=0;
 for(int c=0;c<650;++c){
  int t=r()%22,n=r()%42;std::vector<P> p;
  auto val=[&]()->I{if(c%6==0&&r()%3==0)return r()%2?INT64_MAX-I(r()%6):INT64_MIN+I(r()%6);return I(r()%41)-20;};
  for(int q=0;q<n;++q){auto st=int(r()%(t+1)),en=int(r()%(t+1));if(st>en)std::swap(st,en);p.push_back({val(),val(),val(),I(r()%5)-2,st,en});}
  for(bool colors:{false,true}){
   auto ref=brute(t,p,colors);
   for(auto method:{M::Automatic,M::StaticSweep,M::Rollback}){
    auto x=dynamic_manhattan_closest_pair(t,p,colors,method);
    if(x.answers!=ref){std::cerr<<"wrong independent fixture "<<c<<"\n";std::abort();}
   }
   total+=t;
  }
 }
 std::cout<<total<<" brute snapshot scores and canonical witnesses, each all three methods\n";
}
static void bench(std::string_view name,int n,int t,int kind,bool colors){
 std::mt19937_64 r(47117);std::vector<P> p;
 for(int i=0;i<n;++i){
  int l=0,h=t;
  if(kind==0){l=int(r()%(t/3));h=t-int(r()%(t/3));}
  else if(kind==1){l=int(r()%t);h=std::min(t,l+1+int(r()%12));}
  else if(kind==3){l=int(r()%t);h=std::min(t,l+1+int(r()%t));}
  p.push_back({I(r()%10000)-5000,I(r()%10000)-5000,I(r()%900)-450,I(r()%7),l,h});
 }
 std::array<std::vector<double>,3> d;
 std::vector<std::optional<Pair>> expected;
 M chosen=M::Automatic;
 for(int rep=0;rep<5;++rep)for(int pass=0;pass<3;++pass){
  const int k=(rep+pass)%3;auto t0=Clock::now();
  auto x=dynamic_manhattan_closest_pair(t,p,colors,k==0?M::StaticSweep:k==1?M::Rollback:M::Automatic);
  d[k].push_back(ms(t0));if(k==2)chosen=x.method;
  if(rep==0&&pass==0)expected=x.answers;
  if(x.answers!=expected){std::cerr<<"mismatch "<<name<<"\n";std::abort();}
 }
 std::cout<<name<<" N="<<n<<" T="<<t<<" colored="<<colors
          <<" static "<<med(d[0])<<" rollback "<<med(d[1])<<" auto "<<med(d[2])
          <<" ms selected "<<(chosen==M::Rollback?"rollback":"static")<<'\n';
}
int main(int argc,char**){if(argc>1){check();return 0;} bench("broad",2800,1600,0,true);bench("short",5000,1600,1,true);bench("identical",5000,1600,2,true);bench("tiny time",3000,20,3,true);bench("broad unrestricted",2800,1600,0,false);}
