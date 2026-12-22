#include "../fast/data-structure/OfflineRectangleOrderStatistics.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>
using namespace std;
using S=eez::fast::OfflineRectangleOrderStatistics;
using I=S::I64;using W=S::Wide;
using P=S::Point;using Q=S::Query;using A=S::Result;
struct Kd {
 struct Node { I lx,rx,ly,ry;int l,r,a=-1,b=-1; };
 vector<Node> t;vector<P> p;
 explicit Kd(const vector<P>&a):p(a){
   auto go=[&](auto&&self,int l,int r,int d)->int{
      if(l==r)return -1;
      Node o{p[l].x,p[l].x,p[l].y,p[l].y,l,r};int id=t.size();t.push_back(o);
      for(int i=l+1;i<r;i++){o.lx=min(o.lx,p[i].x);o.rx=max(o.rx,p[i].x);o.ly=min(o.ly,p[i].y);o.ry=max(o.ry,p[i].y);}
      if(r-l>16){
        int m=(l+r)/2;
        nth_element(p.begin()+l,p.begin()+m,p.begin()+r,[&](P a,P b){return (d%2)?a.y<b.y:a.x<b.x;});
        o.a=self(self,l,m,d+1);o.b=self(self,m,r,d+1);
      }
      t[id]=o;return id;
   };go(go,0,p.size(),0);
 }
 void report(Q q,vector<pair<I,I>>& out)const{
   if(t.empty()||q.l>=q.r||q.b>=q.t)return;
   auto go=[&](auto&&self,int id)->void{
      const auto n=t[id];
      if(n.rx<q.l||n.lx>=q.r||n.ry<q.b||n.ly>=q.t)return;
      if(q.l<=n.lx&&n.rx<q.r&&q.b<=n.ly&&n.ry<q.t){
        for(int i=n.l;i<n.r;i++)if(p[i].multiplicity>0)out.emplace_back(p[i].score,p[i].multiplicity);
      } else if(n.a!=-1){self(self,n.a);self(self,n.b);}
      else for(int i=n.l;i<n.r;i++){auto a=p[i];if(q.l<=a.x&&a.x<q.r&&q.b<=a.y&&a.y<q.t&&a.multiplicity>0)out.emplace_back(a.score,a.multiplicity);}
   };go(go,0);
 }
};
optional<A> select(vector<pair<I,I>>&p,I k){
 if(k<=0)return {};
 I all=0;for(auto [v,m]:p)all+=m;if(k>all)return {};
 // Select by record median, accumulate multiplicities to pick side. Ensure
 // geometrically shrinking record count independently of multiplicity.
 int l=0,r=p.size();W sum=0;
 while(l<r){
    int mid=(l+r)/2;
    nth_element(p.begin()+l,p.begin()+mid,p.begin()+r,[](auto a,auto b){return a.first<b.first;});
    I v=p[mid].first,left=0,same=0;W sm=0;
    auto a=partition(p.begin()+l,p.begin()+r,[&](auto x){return x.first<v;});
    auto b=partition(a,p.begin()+r,[&](auto x){return x.first==v;});
    for(auto i=p.begin()+l;i<a;i++){left+=i->second;sm+=W(i->first)*i->second;}
    for(auto i=a;i<b;i++)same+=i->second;
    if(k<=left)r=a-p.begin();
    else if(k<=left+same)return A{v,sum+sm+W(k-left)*v};
    else {l=b-p.begin();k-=left+same;sum+=sm+W(same)*v;}
 }
 std::abort();
}
vector<optional<A>> kd_batch(const vector<P>&p,const vector<Q>&q){
 Kd tree(p);vector<pair<I,I>>z;vector<optional<A>>a;
 for(auto x:q){z.clear();tree.report(x,z);a.push_back(select(z,x.k));}
 return a;
}
int main(){
    std::mt19937_64 rng(898259341);
    for(auto [n,q,mode]:std::vector<std::tuple<int,int,int>>{
          {12000,2800,0},{20000,1800,1},{16000,5000,2},
          {16000,16,3},{20000,2800,4},{20000,1800,5},{20000,1800,6}
    }){
        std::vector<P> pts;std::vector<Q> qs;
        for(int i=0;i<n;++i)pts.push_back({I(rng()%32768),I(rng()%32768),I(rng()%(mode==4?8:100000))-500,I(rng()%5)+1});
        if(mode==6)for(auto& p:pts)p.y=p.x+I(rng()%21)-10;
        for(int i=0;i<q;++i){
            int l=rng()%32768,b=rng()%32768;
            int wx=mode==1?500:mode==2?3500:mode==6?4500:18000;
            int wy=mode==5?40:wx;
            if(mode==6){l=rng()%21000;b=l+6300;}
            qs.push_back({l,l+wx,b,b+wy,1+I(rng()%(mode==1?5:mode==2?160:mode==5?24:10000))});
        }
        std::vector<double> times[2];std::vector<std::optional<A>> expected;
        for(int p=0;p<5;++p)for(int j=0;j<2;++j){
            int route=(p+j)%2;
            auto s=std::chrono::steady_clock::now();
            auto z=route?S::solve(pts,qs):kd_batch(pts,qs);
            times[route].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-s).count());
            if(expected.empty())expected=std::move(z);else if(expected!=z)std::abort();
        }
        for(auto& v:times)std::sort(v.begin(),v.end());
        std::cout<<"N="<<n<<" Q="<<q<<" mode="<<mode<<" KD="<<times[0][2]<<" ms auto="<<times[1][2]<<" ms"<<std::endl;
    }
}
