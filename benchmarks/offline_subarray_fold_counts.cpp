#include "../fast/data-structure/OfflineSubarrayFoldCounts.hpp"
#include "../daily/data-structure/DynamicGcdSubarrays.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <tuple>
using I=std::int64_t;
using V=std::uint64_t;
using S=eez::fast::OfflineSubarrayFoldCounts<V>;
using Query=S::BandQuery;
const auto gg=[](V a,V b){return std::gcd(a,b);};
std::vector<I> direct(const std::vector<V>& a,const std::vector<Query>& qs,int k=1,int u=1000000000){
  std::vector<I> out(qs.size());
  eez::daily::SubarrayFoldRuns<V,decltype(gg)> fold(gg);
  for(std::size_t i=0;i<qs.size();++i){
    const auto [l,r,lo,hi]=qs[i];if(l==r||hi<lo)continue;
    fold.clear();
    for(int j=l;j<r;++j){
      fold.append(a[j]);
      const int e=j-l+1;
      for(const auto s:fold.runs()){
        if(s.value<lo||s.value>hi)continue;
        const int x=std::max(int(s.first),e-u),y=std::min(int(s.last),e-k+1);
        if(x<y)out[i]+=y-x;
      }
    }
  }
  return out;
}
std::vector<I> fixed(const std::vector<V>& a,const std::vector<Query>& qs){
  std::map<V,std::vector<int>> group;
  for(int i=0;i<int(qs.size());++i)if(qs[i].l<qs[i].r)group[qs[i].low].push_back(i);
  std::vector<I> out(qs.size());
  for(const auto& [x,is]:group){
    eez::daily::DynamicGcdSubarrays ds(a,x);
    for(int i:is)out[i]=ds.query(qs[i].l,qs[i].r).count;
  }
  return out;
}
static void stress(){
    constexpr int n=200000;
    std::mt19937_64 rng(22121001);
    std::vector<V> a(n);for(auto& x:a)x=1+rng()%1000000000;
    std::vector<Query> qs(n);
    for(auto& q:qs){
        q.l=rng()%(n-3000);q.r=q.l+3000+rng()%(n-q.l-2999);
        q.low=0;q.high=1+rng()%1000000000;
    }
    auto t=std::chrono::steady_clock::now();
    auto got=S::bands(a,qs,gg);
    double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
    for(int i=0;i<n;++i){
        I d=qs[i].r-qs[i].l;
        if(got[i]<0 || got[i]>d*(d+1)/2)std::abort();
        if(i%11111==0 && got[i]!=direct(a,{qs[i]})[0])std::abort();
    }
    std::cout<<"ICPC-size synthetic N=Q=200000, "<<ms<<" ms, bounds and 19 direct checks passed.\n";
}
int main(int argc,char**){
    if(argc>1){stress();return 0;}
    std::mt19937_64 rng(91002387);
    for(auto [n,qn,targets,shape,band]:std::vector<std::tuple<int,int,int,int,bool>>{
       {16000,3200,96,0,false},{16000,3200,96,1,false},
       {14000,2400,96,0,true},{14000,2400,96,1,true},{14000,2400,96,2,true},
       {18000,1,9,0,true}
    }){
        std::vector<V> a(n);for(auto& x:a)x=1+rng()%500;
        std::vector<Query> qs(qn);
        for(auto& q:qs){
            q.l=rng()%(n/2);q.r=shape==0?q.l+n/3+rng()%(n/8):shape==1?q.l+1+rng()%12:q.l+1+rng()%420;
            q.low=1+rng()%targets;q.high=band?q.low+rng()%25:q.low;
            if(band && rng()%5==0)q.low=0;
        }
        // All methods return the full vector of exact counts for this contract.
        std::vector<I> expect=direct(a,qs);
        const int npaths=band?2:3;
        std::vector<double> elapsed[3];
        for(int p=0;p<5;++p)for(int t=0;t<npaths;++t){
            int path=(p+t)%npaths;
            auto start=std::chrono::steady_clock::now();
            auto ans=path==0?direct(a,qs):path==1?S::bands(a,qs,gg):fixed(a,qs);
            elapsed[path].push_back(std::chrono::duration<double,std::milli>(
                std::chrono::steady_clock::now()-start).count());
            if(ans!=expect)std::abort();
        }
        for(int j=0;j<npaths;++j)std::sort(elapsed[j].begin(),elapsed[j].end());
        std::cout<<"N "<<n<<" Q "<<qn<<" shape "<<shape<<" band "<<band
                 <<" direct "<<elapsed[0][2]<<" ms offline "<<elapsed[1][2]<<" ms";
        if(!band)std::cout<<" existing-fixed-target "<<elapsed[2][2]<<" ms";
        std::cout<<std::endl;
    }
}
