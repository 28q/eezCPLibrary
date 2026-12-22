#include "../fast/geometry/MinimumWeightedEnclosingRectangle.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>

using I=std::int64_t;
using U=std::uint64_t;
using W=__uint128_t;
using P=eez::fast::EnclosingRectanglePoint;
using O=eez::fast::EnclosingRectangleObjective;
using eez::fast::minimum_weighted_enclosing_rectangle;

static W value(I a,I b,I c,I d,O mode) {
    const __int128_t x=__int128_t(c)-a,y=__int128_t(d)-b;
    assert(x>=0&&y>=0);
    return mode==O::area ? W(x)*W(y) : 2*(W(x)+W(y));
}

static std::optional<W> brute(const std::vector<P>& p,U target,O mode) {
    if(!target)return W(0);
    std::vector<I> xs,ys;
    for(auto q:p){xs.push_back(q.x);ys.push_back(q.y);}
    std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());
    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    std::optional<W> best;
    for(I a:xs)for(I b:ys)for(I c:xs)if(a<=c)for(I d:ys)if(b<=d){
        U weight=0;
        for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)weight+=q.weight;
        if(weight<target)continue;
        W new_value=value(a,b,c,d,mode);
        if(!best||new_value<*best)best=new_value;
    }
    return best;
}

static void check(const std::vector<P>&p,U target,O mode) {
    auto got=minimum_weighted_enclosing_rectangle(p,target,mode);
    auto expected=brute(p,target,mode);
    assert(bool(got)==bool(expected));
    if(!got)return;
    auto [a,b,c,d,v,total]=*got;
    U wt=0;for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)wt+=q.weight;
    assert(wt>=target&&wt==total&&v==value(a,b,c,d,mode)&&v==*expected);
}

int main(){
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    for(const auto& p:std::vector<std::vector<P>>{
        {}, {{0,0,0}}, {{0,0,11}}, {{lo,lo,4},{hi,hi,3}}, {{lo,0,3},{hi,0,5}},
        {{2,2,15},{2,2,2},{2,2,0},{3,2,14},{1,7,1}},
        {{0,3,4},{1,2,3},{2,1,1},{3,0,2}},
        {{-3,-2,1},{-3,4,18},{1,2,1},{2,-7,1},{9,-8,1},{9,6,1}}
    })for(U k:{0,1,2,5,6,7,8,11,15,17,20,25,31,100})for(auto o:{O::area,O::perimeter})check(p,k,o);
    std::mt19937_64 g(1299602);
    for(int t=0;t<9500;t++){
        std::vector<P>p;
        const int n=g()%13;U m=0;
        auto coord=[&]()->I{
            if(t%11==0&&g()%5==0)return g()%2?lo:hi;
            return I(g()%15)-7;
        };
        for(int i=0;i<n;i++){
            U w=g()%21;
            p.push_back({coord(),coord(),w});
            m+=w;
        }
        U near=m-std::min(m,g()%20), any=g()%(m+3);
        for(auto o:{O::area,O::perimeter}){check(p,near,o);check(p,any,o);}
    }
    {
        std::vector<P>p{{lo,lo,1},{hi,hi,std::numeric_limits<U>::max()-1}};
        auto a=minimum_weighted_enclosing_rectangle(p,std::numeric_limits<U>::max());
        assert(a&&a->objective==W(std::numeric_limits<U>::max())*std::numeric_limits<U>::max());
        assert(a->covered_weight==std::numeric_limits<U>::max());
        p.push_back({0,0,1});
        bool overflow=false;
        try{(void)minimum_weighted_enclosing_rectangle(p,0);}
        catch(const std::overflow_error&){overflow=true;}
        assert(overflow);
    }
    {
        std::vector<P>p{{0,0,1},{1,1,1},{2,2,1}};
        bool blocked=false;
        try{(void)minimum_weighted_enclosing_rectangle(p,2,O::area,0);}
        catch(const std::length_error&){blocked=true;}
        assert(blocked);
    }
    std::cout<<"38,224 independent minimum-area/perimeter and witness cases\n";
}
