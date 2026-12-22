#include "../fast/geometry/MinimumWeightedEnclosingRectangle.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using I=std::int64_t;
using U=std::uint64_t;
using W=__uint128_t;
using P=eez::fast::EnclosingRectanglePoint;
using O=eez::fast::EnclosingRectangleObjective;

// Compare with no 2D fringe trim: x endpoints are restricted by the
// exact omitted-mass budget, then all active y records are swept.
static W general(std::vector<P> p,U target,O mode){
    U total=0;
    I lo_x=0,hi_x=0,lo_y=0,hi_y=0;
    U ml_x=0,mh_x=0,ml_y=0,mh_y=0;
    for(auto q:p)if(q.weight){
        if(!total||q.x<lo_x){lo_x=q.x;ml_x=q.weight;}
        else if(q.x==lo_x)ml_x+=q.weight;
        if(!total||q.x>hi_x){hi_x=q.x;mh_x=q.weight;}
        else if(q.x==hi_x)mh_x+=q.weight;
        if(!total||q.y<lo_y){lo_y=q.y;ml_y=q.weight;}
        else if(q.y==lo_y)ml_y+=q.weight;
        if(!total||q.y>hi_y){hi_y=q.y;mh_y=q.weight;}
        else if(q.y==hi_y)mh_y+=q.weight;
        total+=q.weight;
    }
    U omit=total-target;
    if(ml_x>omit&&mh_x>omit&&ml_y>omit&&mh_y>omit){
        W dx=U(hi_x)-U(lo_x),dy=U(hi_y)-U(lo_y);
        return mode==O::area?dx*dy:2*(dx+dy);
    }
    std::sort(p.begin(),p.end(),[](auto a,auto b){return a.x<b.x;});
    std::vector<std::pair<I,U>>xs;
    for(auto a:p)if(a.weight){
        if(xs.empty()||xs.back().first!=a.x)xs.emplace_back(a.x,a.weight);
        else xs.back().second+=a.weight;
    }
    U left=0,right=0;
    I xl=xs.front().first,xr=xs.back().first;
    for(auto[x,u]:xs){xl=x;if(u>omit-left)break;left+=u;}
    for(auto i=xs.rbegin();i!=xs.rend();++i){xr=i->first;if(i->second>omit-right)break;right+=i->second;}
    std::sort(p.begin(),p.end(),[](auto a,auto b){return a.y<b.y;});
    std::vector<std::pair<I,U>>active;
    W best=~W(0);
    for(auto[l,unused]:xs)if(l<=xl)for(auto[r,unused2]:xs)if(r>=xr&&r>=l){
        active.clear();U wt=0;
        for(auto a:p)if(l<=a.x&&a.x<=r&&a.weight){
            if(active.empty()||active.back().first!=a.y)active.emplace_back(a.y,a.weight);
            else active.back().second+=a.weight;
            wt+=a.weight;
        }
        if(wt<target)continue;
        U have=0;std::size_t j=0;
        for(std::size_t i=0;i<active.size();i++){
            while(j<active.size()&&have<target)have+=active[j++].second;
            if(have<target)break;
            W dx=U(r)-U(l),dy=U(active[j-1].first)-U(active[i].first);
            best=std::min(best,mode==O::area?dx*dy:2*(dx+dy));
            if(!best)return best;
            have-=active[i].second;
        }
    }
    return best;
}

int main(){
    std::mt19937_64 rng(11503);
    for(auto[n,trim,mode]:{std::tuple{50000,24,0},std::tuple{16000,55,0},std::tuple{65000,240,1},
                          std::tuple{100,45,2},std::tuple{150,145,3},std::tuple{50000,0,4}}){
        std::vector<P>p;U total=0;
        for(int i=0;i<n;i++){
            const I x=I(rng()%10000007),y=I(rng()%10000103);U m=mode==1?70+rng()%190:1;
            p.push_back({mode==1?x%80:x,mode==1?y%80:y,m});
            total+=m;
        }
        const U target=total-U(trim);
        const O objective=mode==3?O::perimeter:O::area;
        std::vector<double>a,b;W expected=~W(0);
        for(int k=0;k<5;k++)for(int j=0;j<2;j++){
            bool fast=(k+j)%2;
            auto s=std::chrono::steady_clock::now();
            W got;
            if(fast){auto r=eez::fast::minimum_weighted_enclosing_rectangle(p,target,objective);assert(r);got=r->objective;}
            else got=general(p,target,objective);
            auto t=std::chrono::steady_clock::now();
            (fast?a:b).push_back(std::chrono::duration<double,std::milli>(t-s).count());
            if(expected==~W(0))expected=got;
            assert(expected==got);
        }
        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
        std::cout<<"n="<<n<<" outlier-weight="<<trim<<" mode="<<mode<<" fast "<<a[2]<<" vs x-pruned full-y "<<b[2]<<" ms\n"<<std::flush;
    }
}
