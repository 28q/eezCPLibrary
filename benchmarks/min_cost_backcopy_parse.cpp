#include "../fast/string/MinCostBackcopyParse.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>
using S=eez::fast::MinCostBackcopyParse;using I=S::I64;using W=S::Wide;
using V=std::vector<I>;using T=std::vector<S::Tier>;
static I reference(const V& a,const V& w,const T& tiers){
    int n=int(a.size());
    std::optional<eez::daily::SuffixIndex> idx;
    for(auto t:tiers)if(t.max_distance-t.min_distance>=16){
        idx.emplace(std::span<const I>(a));break;
    }
    std::vector<I> d(n+1,std::numeric_limits<I>::max());
    d[0]=0;
    for(int p=0;p<n;++p){
        d[p+1]=std::min(d[p+1],d[p]+w[p]);
        for(auto t:tiers){
            int far=std::min(n-p,t.max_length);
            if(far<t.min_length)continue;
            int best=0;
            int dlo=t.allow_overlap?t.min_distance:std::max(t.min_distance,t.min_length);
            for(int src=std::max(0,p-t.max_distance);src<=p-dlo && best<far;++src){
                const int limit=t.allow_overlap?far:std::min(far,p-src);
                if(limit<=best)continue;
                int l=0;
                if(idx)l=std::min(idx->lce(src,p),limit);
                else while(l<limit && a[src+l]==a[p+l])++l;
                best=std::max(best,l);
            }
            I base=d[p]+t.base;
            for(int l=t.min_length;l<=best;++l)
                d[p+l]=std::min(d[p+l],base+t.per_symbol*l);
        }
    }
    return d[n];
}
int main(){
    std::mt19937 rng(502571);
    for(auto [n,alpha,dlo,dhi,k,u,count,overlap]:std::vector<std::tuple<int,int,int,int,int,int,int,bool>>{
        {12000,1,1,12000,3,12000,1,false},{7500,4,1,7500,3,7500,1,false},
        {12000,4,1,12000,3,24,1,true},{12000,4,8,8,2,7,1,false},
        {12000,4,8,14,2,7,1,false},{12000,1,100,3100,3,1000,3,false},
        {16,10,4,7,2,5,1,true}
    }){
        V a(n),w(n);
        for(auto& x:a)x=rng()%alpha;
        for(auto& x:w)x=int(rng()%31)-15;
        T tiers;
        for(int t=0;t<count;++t){
            int shift=t*(dhi-dlo+1);
            tiers.push_back({dlo+shift,dhi+shift,k,u,2-t,t-1,overlap});
        }
        const int reps=n<20?1000:1;
        std::vector<double> elapsed[2];
        auto one=[&](bool fast){
            auto tic=std::chrono::steady_clock::now();W s=0;
            for(int i=0;i<reps;++i)
                s+=fast?S::solve(a,w,tiers,{false}).cost:reference(a,w,tiers);
            elapsed[fast].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-tic).count()/reps);
            return s;
        };
        for(int i=0;i<5;++i){auto x=one(i%2==0);auto y=one(i%2!=0);if(x!=y)std::abort();}
        std::sort(elapsed[0].begin(),elapsed[0].end());std::sort(elapsed[1].begin(),elapsed[1].end());
        std::cout<<"N="<<n<<" alpha="<<alpha<<" distance="<<dlo<<".."<<dhi<<" tiers="<<count
           <<" overlap="<<overlap<<" ref="<<elapsed[0][2]<<" ms fast="<<elapsed[1][2]
           <<" ms ratio="<<elapsed[0][2]/elapsed[1][2]<<std::endl;
    }
}
