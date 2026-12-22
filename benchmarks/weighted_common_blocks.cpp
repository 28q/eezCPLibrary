#include "../fast/string/WeightedCommonBlocks.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <numeric>
#include <random>
#include <span>
#include <tuple>
#include <utility>
#include <vector>
using I=std::int64_t;
std::vector<I> pref(const std::vector<I>& x) {
  std::vector<I> p(x.size()+1); for (std::size_t i=0;i<x.size();++i) p[i+1]=p[i]+x[i];return p;
}

I dense(const std::vector<I>& a,const std::vector<I>& b,const std::vector<I>& wa,
  const std::vector<I>& wb,int k,int u,I bonus) {
  const int n=a.size(),m=b.size();
  if(k>std::min(n,m))return 0;
  const auto pa=pref(wa),pb=pref(wb);
  std::vector<std::vector<I>> dp(k+1,std::vector<I>(m+1));
  std::vector<int> old(m+1),run(m+1);
  std::vector<std::deque<std::pair<I,int>>> q(n+m+1);
  for(int i=1;i<=n;++i) {
    auto& now=dp[i%(k+1)];const auto& prev=dp[(i-1)%(k+1)];
    const auto& kp=dp[(i+k+2)%(k+1)];
    for(int j=1;j<=m;++j) {
      run[j]= a[i-1]==b[j-1] ? old[j-1]+1 : 0;
      I val=std::max(now[j-1],prev[j]);
      if(run[j]>=k) {
        auto& d=q[n+j-i];
        if(run[j]==k)d.clear();
        I x=kp[j-k]-pa[i-k]-pb[j-k]+bonus;
        while(!d.empty()&&d.back().first<=x)d.pop_back();
        d.emplace_back(x,i-k);
        while(d.front().second<i-u)d.pop_front();
        val=std::max(val,d.front().first+pa[i]+pb[j]);
      }
      now[j]=val;
    }
    old.swap(run);
  }
  return dp[n%(k+1)][m];
}

int main(){
    using S=eez::fast::WeightedCommonBlocks;
    std::mt19937 rng(271276);
    for(auto [n,sigma,k,u]:std::vector<std::tuple<int,int,int,int>>{
        {4000,1,4,17},{5000,4,3,17},{9000,4,5,17},{9000,16,3,17},{1500,4,1,12},{32,4,2,8}
    }){
        std::vector<I>a(n),b(n),wa(n),wb(n);
        for(auto& x:a)x=rng()%sigma;
        for(auto& x:b)x=rng()%sigma;
        for(auto& x:wa)x=int(rng()%23)-11;
        for(auto& x:wb)x=int(rng()%23)-11;
        std::vector<double>d,s; S::Method picked{};
        auto one=[&](bool ref){
            auto t=std::chrono::steady_clock::now();S::Wide ans;
            if(ref)ans=dense(a,b,wa,wb,k,u,3);
            else {auto r=S::solve(a,b,wa,wb,k,u,3,{S::Method::automatic,false});ans=r.score;picked=r.method;}
            auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
            (ref?d:s).push_back(ms);return ans;
        };
        for(int i=0;i<5;++i){auto x=one(i%2==0);auto y=one(i%2==1);if(x!=y)std::abort();}
        std::sort(d.begin(),d.end());std::sort(s.begin(),s.end());
        std::cout<<"n="<<n<<" alphabet="<<sigma<<" K="<<k<<" picked="<<(picked==S::Method::dense?"dense":"sparse")
          <<" dense_ref="<<d[2]<<" ms adaptive="<<s[2]<<" ms ratio="<<d[2]/s[2]<<std::endl;
    }
}
