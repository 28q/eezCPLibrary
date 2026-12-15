#include "../fast/geometry/RectangleCoverage.hpp"
#include <cassert>
#include <limits>
#include <random>
using namespace eez::fast::coverage;
using U=__uint128_t;
using I=std::int64_t;
void unique(std::vector<I>&a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}
U grid_gap(I a,I b){return U(__int128_t(b)-a);}
Profile grid(const std::vector<Rectangle>& a,int k){
 std::vector<I>x,y;
 for(auto z:a){x.push_back(z.xl);x.push_back(z.xr);y.push_back(z.yl);y.push_back(z.yr);}unique(x);unique(y);
 int n=x.size(),m=y.size(); std::vector<int>d(n*m);
 Profile p; p.at_least.resize(k);
 for(int i=0;i+1<n;++i)for(int j=0;j+1<m;++j){
  int& s=d[i*m+j];for(auto z:a)s+=z.xl<=x[i]&&x[i]<z.xr&&z.yl<=y[j]&&y[j]<z.yr;
  if(s>p.peak){p.peak=s;p.witness={x[i],y[j]};}
 }
 for(int i=0;i+1<n;++i)for(int j=0;j+1<m;++j)for(int h=1;h<=std::min(k,d[i*m+j]);++h){
  U w=grid_gap(x[i],x[i+1]),l=grid_gap(y[j],y[j+1]);auto& z=p.at_least[h-1];
  z.area+=w*l;
  z.perimeter+=l*((i==0||d[(i-1)*m+j]<h)+(i+2==n||d[(i+1)*m+j]<h));
  z.perimeter+=w*((j==0||d[i*m+j-1]<h)+(j+2==m||d[i*m+j+1]<h));
 }
 return p;
}
int main(){
 std::mt19937 rng(502431);
 for(int tc=0;tc<2600;++tc){
  int n=rng()%19,k=rng()%7;
  std::vector<Rectangle> a;
  for(int i=0;i<n;++i){
   I x=int(rng()%17)-8,y=int(rng()%17)-8;
   a.push_back({x,y,x+I(rng()%11),y+I(rng()%11)});
   if(i&&rng()%4==0)a.back()=a.front();
  }
  auto p=analyze(a,k),q=grid(a,k);
  assert(p.peak==q.peak&&p.witness==q.witness);
  for(int j=0;j<k;++j){
   assert(p.at_least[j].area==q.at_least[j].area);
   assert(p.at_least[j].perimeter==q.at_least[j].perimeter);
  }
 }
 auto s=analyze({{0,0,1,1},{1,0,2,1}},3);
 assert(s.peak==1&&s.at_least[0].perimeter==6&&s.at_least[1].perimeter==0);
 const I a=std::numeric_limits<I>::min(), b=std::numeric_limits<I>::max();
 auto h=analyze({{a,a,b,b},{a,a,b,b},{b,a,b,b}},3);
 U side=(U(1)<<64)-1;
 assert(h.peak==2&&h.witness->first==a&&h.witness->second==a);
 assert(h.at_least[1].area==side*side&&h.at_least[1].perimeter==4*side);
 assert(h.at_least[2].area==0&&h.at_least[2].perimeter==0);
 int bad=0;
 try{(void)analyze({{1,0,0,1}});}catch(const std::invalid_argument&){++bad;}
 try{(void)analyze({},-1);}catch(const std::invalid_argument&){++bad;}
 try{(void)analyze({{0,0,1,1}},1,1);}catch(const std::length_error&){++bad;}
 assert(bad==3);
}
