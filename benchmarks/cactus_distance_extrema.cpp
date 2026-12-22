#include "../fast/graph/CactusDistanceExtrema.hpp"
#include "../daily/graph/BlockCutForest.hpp"
#include "../daily/tree/TreeDiameter.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <chrono>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using W=__int128_t;
using U=uint64_t;
struct Arc{int a,b;U len;};
struct Score{W d=0;int who=-1;bool operator==(const Score&)const=default;};
struct Inc{int i,v,block;};
using Target=optional<int64_t>;
bool better(Score a,Score b,bool maximum){
  if(a.who<0)return false;
  if(b.who<0)return true;
  if(a.d!=b.d)return maximum ? a.d>b.d : a.d<b.d;
  return a.who<b.who;
}
Score take(Score a,Score b,bool maximum){return better(b,a,maximum)?b:a;}
Score offset(Score a,W delta){if(a.who>=0)a.d+=delta;return a;}
struct Block{vector<int>v;vector<W>x;vector<int>edges;};
struct Index {
 int n;
 vector<Block> blocks;
 vector<vector<int>> incident;
 vector<Inc> id;
 vector<int> parents,order;
 explicit Index(int v,const vector<Arc>& es):n(v),incident(n){
   vector<pair<int,int>>ends;for(auto a:es)ends.emplace_back(a.a,a.b);
   eez::daily::BlockCutForest cut(n,ends);
   const auto& bs=cut.blocks(); const auto& bs_for_edge=cut.edge_blocks();
   vector<vector<int>> byblock(bs.size());for(int i=0;i<int(es.size());i++)byblock[bs_for_edge[i]].push_back(i);
   vector<pair<int,int>>degrees(n);
   for(int b=0;b<int(bs.size());b++){
     const auto& bag=byblock[b];if(bag.empty())continue;
     Block z;
     if(bag.size()==1){auto e=es[bag[0]];z.v={e.a,e.b};z.x={0,W(e.len)};}
     else{
       if(bag.size()!=bs[b].size())throw invalid_argument("non-cactus");
       for(int x:bs[b])degrees[x]={-1,-1};
       auto place=[&](int x,int e){auto&[p,q]=degrees[x];if(p<0)p=e;else if(q<0)q=e;else throw invalid_argument("non-cactus degree");};
       for(auto i:bag){place(es[i].a,i);place(es[i].b,i);}
       int s=bs[b][0],j=s,prev=-1;
       W p=0;do{
         auto[a,c]=degrees[j];if(a<0||c<0||z.v.size()>=bag.size())throw invalid_argument("non-cactus cycle");
         int e=a!=prev?a:c;auto k=es[e];z.v.push_back(j);z.x.push_back(p);
         p+=k.len;prev=e;j=k.a==j?k.b:k.a;
       }while(j!=s);
       if(z.v.size()!=bag.size())throw invalid_argument("non-cactus block");
       z.x.push_back(p);
     }
     int block=blocks.size();
     for(int i=0;i<int(z.v.size());i++){int k=int(id.size());id.push_back({i,z.v[i],block});incident[z.v[i]].push_back(k);z.edges.push_back(k);}
     blocks.push_back(move(z));
   }
   parents.assign(n+blocks.size(),-2);
   for(int s=0;s<n;s++)if(parents[s]==-2){
     size_t start=order.size();order.push_back(s);parents[s]=-1;
     for(size_t k=start;k<order.size();k++){
       int u=order[k];const auto&es=u<n?incident[u]:blocks[u-n].edges;
       for(auto i:es)if(i!=parents[u]){
         auto e=id[i];int z=u<n?n+e.block:e.v;
         assert(parents[z]==-2);parents[z]=i;order.push_back(z);
       }
     }
   }
 }
 Score seed(const vector<Target>&wt,int v)const {return wt[v]?Score{*wt[v],v}:Score{};}
 // Flag "rmq" selects independent block kernel: upper_bound + static max tree,
 // keeping graph setup, traversal and return contract identical.
 vector<Score> solve(const vector<Target>&wt,bool maximum,bool exclude_self,int method=0)const{
   vector<array<Score,2>>value(id.size());
   vector<Score>ans(n);
   for(auto it=order.rbegin();it!=order.rend();it++){
     int v=*it,e=parents[v];if(e<0)continue;
     auto k=id[e];
     if(v<n){
       auto b=seed(wt,v);
       for(auto a:incident[v])if(a!=e)b=take(b,value[a][1],maximum);
       value[e][0]=b;
     }else{
       const auto&q=blocks[v-n];
       Score out;
       for(int i=0;i<int(q.v.size());i++)if(i!=k.i){
         W d=q.x[i]-q.x[k.i];if(d<0)d=-d;
         if(q.x.size()!=2)d=min(d,q.x.back()-d);
         out=take(out,offset(value[q.edges[i]][0],d),maximum);
       }
       value[e][1]=out;
     }
   }
   vector<W>x;
   vector<Score>tag;
   vector<int>dq;
   vector<Score>seg;
   for(int v:order){
     if(v<n){
       Score before;int owner=-2;
       Score best=seed(wt,v),runner;
       for(auto a:incident[v]){
         const auto val=value[a][1];before=take(before,val,maximum);
         if(better(val,best,maximum)){runner=best;best=val;owner=a;}
         else runner=take(runner,val,maximum);
       }
       ans[v]=exclude_self?before:best;
       for(auto a:incident[v])value[a][0]=owner==a?runner:best;
       continue;
     }
     const auto&b=blocks[v-n];const int s=b.v.size();
     if(b.x.size()==2){
       value[b.edges[0]][1]=offset(value[b.edges[1]][0],b.x[1]);value[b.edges[1]][1]=offset(value[b.edges[0]][0],b.x[1]);continue;
     }
     for(auto e:b.edges)value[e][1]={};
     const W per=b.x.back();
     if(method==2){
       for(int i=0;i<s;i++)for(int j=0;j<s;j++)if(i!=j){
         W d=b.x[j]-b.x[i];if(d<0)d=-d;auto&out=value[b.edges[i]][1];
         out=take(out,offset(value[b.edges[j]][0],min(d,per-d)),maximum);
       }
       continue;
     }
     x.resize(2*s);tag.resize(2*s);
     for(int rev:{0,1}){
       for(int a=0;a<s;a++){
          int i=rev?(a==0?0:s-a):a;
          x[a]=rev&&a>0?per-b.x[i]:b.x[i];x[s+a]=x[a]+per;
          const auto in=value[b.edges[i]][0];
          tag[a]=offset(in,x[a]);tag[s+a]=offset(in,x[s+a]);
       }
       if(method==0){
         int j=1;dq.clear();size_t h=0;
         for(int a=0;a<s;a++){
           while(h<dq.size()&&dq[h]<=a)h++;
           j=max(j,a+1);
           while(j<a+s&&2*(x[j]-x[a])<=per){
             if(tag[j].who>=0){
               while(h<dq.size()&&better(tag[j],tag[dq.back()],maximum))dq.pop_back();
               dq.push_back(j);
             }
             j++;
           }
           if(h<dq.size()){
             int i=rev?(a==0?0:s-a):a;auto&out=value[b.edges[i]][1];
             out=take(out,offset(tag[dq[h]],-x[a]),maximum);
           }
         }
       }else{
         const int base=2*s;seg.resize(2*base);
         copy(tag.begin(),tag.end(),seg.begin()+base);
         for(int j=base-1;j>0;j--)seg[j]=take(seg[2*j],seg[2*j+1],maximum);
         for(int a=0;a<s;a++){
           int l=a+1+base,r=int(upper_bound(x.begin()+a+1,x.begin()+a+s,x[a]+per/2)-x.begin())+base;
           Score best;for(;l<r;l/=2,r/=2){if(l%2)best=take(best,seg[l++],maximum);if(r%2)best=take(best,seg[--r],maximum);}
           int i=rev?(a==0?0:s-a):a;auto&out=value[b.edges[i]][1];out=take(out,offset(best,-x[a]),maximum);
         }
       }
     }
   }
   return ans;
 }
};
int main(){
  using S=eez::fast::CactusDistanceExtrema;
  mt19937_64 rng(512170);
  const int n=70000;
  for(auto [name,group]:vector<pair<const char*,int>>{
      {"one-long-cycle",n},{"triangles",2},{"nineteen-cycles",18},{"mixed-width-500",500}
  }){
    vector<Arc> old;vector<S::Edge> es;vector<Target> prize(n);
    vector<int> p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);
    for(int i=1;i<n;){
      const int k=min(n-i,group);int last=i-1;
      for(int j=0;j<k;++j){es.push_back({p[last],p[i+j],rng()%10000});last=i+j;}
      es.push_back({p[i-1],p[last],rng()%10000});i+=k;
    }
    shuffle(es.begin(),es.end(),rng);
    for(auto e:es)old.push_back({e.u,e.v,e.length});
    for(auto& v:prize)v=int64_t(rng()%39226)-17000;
    vector<Score> expected=Index(n,old).solve(prize,true,true,1);
    vector<double> full[3],kernel[3];
    int routes=group<20?3:2;
    for(int r=0;r<5;++r)for(int j=0;j<routes;++j){
      int mode=(r+j)%routes;
      auto a=chrono::steady_clock::now(),b=a,c=a;
      if(mode==0){
        S g(n,es);b=chrono::steady_clock::now();
        auto z=g.solve(prize,S::Objective::maximum,true);c=chrono::steady_clock::now();
        for(int i=0;i<n;++i)if(z[i].score!=expected[i].d || z[i].vertex!=expected[i].who)abort();
      }else{
        Index g(n,old);b=chrono::steady_clock::now();
        auto z=g.solve(prize,true,true,mode);c=chrono::steady_clock::now();
        if(z!=expected)abort();
      }
      full[mode].push_back(chrono::duration<double,milli>(c-a).count());
      kernel[mode].push_back(chrono::duration<double,milli>(c-b).count());
    }
    cout<<name;
    for(int i=0;i<routes;++i){
      sort(full[i].begin(),full[i].end());sort(kernel[i].begin(),kernel[i].end());
      cout<<" "<<full[i][2]<<"/"<<kernel[i][2]<<" ms";
    }
    cout<<" (total/profile, production / RMQ / small direct if present)\n"<<flush;
  }
  using namespace eez::daily;
  vector<S::Edge> seg;vector<TreeLengthEdge> ordinary;
  for(int i=1;i<n;++i){
    const int v=rng()%i;const U len=rng()%400;
    seg.push_back({i,v,len});ordinary.push_back({i,v,static_cast<int64_t>(len)});
  }
  const auto ref=tree_diameter(n,ordinary).eccentricity;vector<double> time[2];
  for(int i=0;i<5;++i)for(int j=0;j<2;++j){
    int path=(i+j)%2;auto a=chrono::steady_clock::now(),b=a;
    if(path){
      auto z=S(n,seg).solve(S::Objective::maximum);b=chrono::steady_clock::now();
      for(int v=0;v<n;++v)if(z[v].score!=ref[v])abort();
    }else{
      auto z=tree_diameter(n,ordinary);b=chrono::steady_clock::now();
      if(z.eccentricity!=ref)abort();
    }
    time[path].push_back(chrono::duration<double,milli>(b-a).count());
  }
  for(auto& x:time)sort(x.begin(),x.end());
  cout<<"tree-only eccentricity "<<time[0][2]<<" / "<<time[1][2]<<" ms\n";
}
