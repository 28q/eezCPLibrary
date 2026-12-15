#include "../daily/optimization/WeightedSlopeTrick.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using ST=eez::daily::WeightedSlopeTrick;
using W=ST::Wide;

int main() {
    std::mt19937 rng(781621);
    constexpr int radius=180;
    for (int t=0;t<400;++t) {
        ST batched(t), units(t+1);
        std::vector<long long> dp(2*radius+1);
        for (int q=0;q<30;++q) {
            int type=rng()%6, a=int(rng()%25)-12, w=rng()%6;
            if (type<3) {
                auto add=[&](ST& s,int weight) {
                    if(type==0) s.add_left(a,weight);
                    if(type==1) s.add_right(a,weight);
                    if(type==2) s.add_abs(a,weight);
                };
                add(batched,w);
                for(int i=0;i<w;++i) add(units,1);
                for(int x=-radius;x<=radius;++x)
                    dp[x+radius]+=w*(type==0?std::max(a-x,0):type==1?std::max(x-a,0):std::abs(a-x));
            } else {
                int lo=int(rng()%7)-3, hi=int(rng()%7)-3;
                if(lo>hi) std::swap(lo,hi);
                auto new_dp=dp;
                for(int x=-radius;x<=radius;++x) {
                    if(type==3) {
                        int l=std::clamp(x-hi,-radius,radius)+radius;
                        int r=std::clamp(x-lo,-radius,radius)+radius;
                        new_dp[x+radius]=*std::min_element(dp.begin()+l,dp.begin()+r+1);
                    } else if(type==4)
                        new_dp[x+radius]=*std::min_element(dp.begin()+x+radius,dp.end());
                    else
                        new_dp[x+radius]=*std::min_element(dp.begin(),dp.begin()+x+radius+1);
                }
                dp=std::move(new_dp);
                if(type==3) { batched.shift(lo,hi); units.shift(lo,hi); }
                if(type==4) { batched.clear_left(); units.clear_left(); }
                if(type==5) { batched.clear_right(); units.clear_right(); }
            }
            long long best=LLONG_MAX;
            int first=101,last=-101;
            for(int x=-85;x<=85;++x) {
                auto v=dp[x+radius];
                assert(batched.evaluate(x)==v && units.evaluate(x)==v);
                if(v<best) { best=v; first=x; }
                if(v==best) last=x;
            }
            assert(batched.minimum()==best && units.minimum()==best);
            auto [lo,hi]=batched.minimizers();
            if(first>-85) assert(lo==first);
            if(last<85) assert(hi==last);
        }
    }
    ST extreme(1);
    extreme.add_left(LLONG_MAX,LLONG_MAX-1);
    extreme.add_right(LLONG_MIN);
    assert(extreme.minimum()==W(LLONG_MAX)-LLONG_MIN);
    assert(extreme.evaluate(LLONG_MIN)==W(LLONG_MAX-1)*(W(LLONG_MAX)-LLONG_MIN));
    bool rejected=false;
    try { extreme.shift(0,1); } catch(const std::overflow_error&) { rejected=true; }
    assert(rejected && extreme.minimizers().first==LLONG_MAX);
    // A pending lazy tag can exceed long long even when each shifted
    // breakpoint and each operation's shift are individually representable.
    ST lazy(3);
    lazy.add_left(LLONG_MIN, LLONG_MAX-2);
    lazy.add_left(LLONG_MIN+1, 1);
    lazy.add_left(LLONG_MIN+2, 1);
    lazy.shift(LLONG_MAX, LLONG_MAX);
    lazy.shift(LLONG_MAX-1, LLONG_MAX-1);
    assert(lazy.minimizers().first==LLONG_MAX);
    assert(lazy.evaluate(LLONG_MAX-1)==1);
    assert(lazy.evaluate(LLONG_MIN)==W(LLONG_MAX-2)*(W(LLONG_MAX)-2-LLONG_MIN)
           +(W(LLONG_MAX)-1-LLONG_MIN)+(W(LLONG_MAX)-LLONG_MIN));
    ST large(2);
    for(int i=0;i<16000;++i) large.add_abs(i-8000,1000000000);
    assert(large.minimum()==W(64000000)*1000000000);
    large.clear_left(); large.clear_right();
    assert(!large.minimizers().first && !large.minimizers().second);
    assert(large.evaluate(LLONG_MIN)==large.minimum());
    ST moved(std::move(large));
    assert(moved.minimum()==W(64000000)*1000000000);
}
