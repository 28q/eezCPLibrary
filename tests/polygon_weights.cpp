#include "../fast/geometry/PolygonWeights.hpp"
#include <cassert>
#include <random>
#include <string>
using P=eez::fast::PolygonWeights;using Point=P::Point;using W=P::Wide;
W cross(Point a,Point b,Point p){return (W(b.x)-a.x)*(W(p.y)-a.y)-(W(b.y)-a.y)*(W(p.x)-a.x);}
P::Result slow(const std::vector<Point>& v,const std::vector<P::Sample>& s,const std::vector<int>& q){
 P::Result r{};int n=q.size();
 bool deg=n==3&&cross(v[q[0]],v[q[1]],v[q[2]])==0;
 for(auto [p,w]:s){
  int wind=0;bool border=false;
  for(int i=0;i<n;++i){
   Point a=v[q[i]],b=v[q[(i+1)%n]];auto c=cross(a,b,p);
   if(!c&&std::min(a.x,b.x)<=p.x&&p.x<=std::max(a.x,b.x)&&std::min(a.y,b.y)<=p.y&&p.y<=std::max(a.y,b.y))border=true;
   if(a.y<=p.y&&p.y<b.y&&c>0)++wind;
   if(b.y<=p.y&&p.y<a.y&&c<0)--wind;
  }
  if(border)r.boundary+=w;else if(wind&&!deg)r.inside+=w;else r.outside+=w;
 }
 return r;
}
void equal(P::Result a,P::Result b){assert(a.inside==b.inside&&a.boundary==b.boundary&&a.outside==b.outside);}
#include <limits>

int main(){
 std::mt19937 rng(55213);
 for(int z=0;z<550;++z){
  std::vector<Point> v{{0,0},{4,0},{4,4},{2,2},{0,4},{-2,2}};
  for(int i=0;i<9;++i)v.push_back({int(rng()%11)-5,z%3?int(rng()%11)-5:0});
  std::vector<P::Sample> s;
  for(int i=0;i<28;++i)s.push_back({{int(rng()%11)-5,int(rng()%11)-5},int(rng()%2001)-1000});
  s.push_back({{3,3},7});s.push_back({{3,3},-2});s.push_back({{2,0},-9});
  for(auto p:v)if(rng()%3==0)s.push_back({p,17});
  P index(v,s);
  std::vector<int> ids{0,1,2,3,4,5};
  for(int i=0;i<10;++i){
   equal(index.polygon(ids),slow(v,s,ids));
   std::reverse(ids.begin(),ids.end());
   std::rotate(ids.begin(),ids.begin()+rng()%ids.size(),ids.end());
  }
  for(int i=0;i<25;++i){
   int a=rng()%v.size(),b=rng()%v.size(),c=rng()%v.size();
   equal(index.triangle(a,b,c),slow(v,s,{a,b,c}));
  }
 }

 using P=eez::fast::PolygonWeights;using I=std::int64_t;using W=P::Wide;
 I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();
 P f({{a,a},{b,a},{b,b},{a,b},{0,0},{a,a}},
     {{{0,0},b},{{b,b},a},{{0,a},7},{{a,0},-9},{{a,a},2},{{b,0},-6},{{0,0},11}});
 for(auto ids:std::vector<std::vector<int>>{{0,1,2,3},{3,2,1,0}}){
  auto x=f.polygon(ids);assert(x.inside==W(b)+11&&x.boundary==W(a)-6&&x.outside==0);
 }
 auto y=f.triangle(0,2,5);
 assert(y.inside==0&&y.boundary==W(b)+11+W(a)+2&&y.outside==-8);

 int rejected=0;
 try{(void)f.triangle(2,0,-1);}catch(const std::out_of_range&){++rejected;}
 try{(void)f.polygon({0,1,5,0});}catch(const std::invalid_argument&){++rejected;}
 try{(void)P({{0,0},{0,1},{1,1}},{},2);}catch(const std::length_error&){++rejected;}
 assert(rejected==3);
}
