#include "../daily/string/QuadraticWordWrap.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Id=std::size_t;
using U=std::uint64_t;
using V=std::uint32_t;
using Words=std::vector<V>;

static std::optional<U> direct(const Words& w,V width,V gap,bool last) {
    std::vector<std::optional<U>> dp(w.size()+1);
    dp[0]=0;
    for (Id i=0;i<w.size();++i) if (dp[i]) {
        U used=0;
        for (Id j=i;j<w.size();++j) {
            used+=w[j]+(i!=j ? gap : 0);
            if (used>width) break;
            const U slack=width-used;
            const U cost=*dp[i]+(last && j+1==w.size() ? 0 : slack*slack);
            if (!dp[j+1] || *dp[j+1]>cost) dp[j+1]=cost;
        }
    }
    return dp.back();
}

static void verify(const Words& w,V width,V gap,bool last) {
    const auto got=quadratic_word_wrap(w,width,gap,last);
    assert(got.has_value()==direct(w,width,gap,last).has_value());
    if (!got) return;
    assert(got->cost==direct(w,width,gap,last));
    const auto& b=got->boundaries;
    assert(!b.empty() && b.front()==0 && b.back()==w.size());
    U actual=0;
    for (Id i=1;i<b.size();++i) {
        assert(b[i-1]<b[i] && b[i]<=w.size());
        U used=U(gap)*(b[i]-b[i-1]-1);
        for (Id j=b[i-1];j<b[i];++j) used+=w[j];
        assert(used<=width);
        if (!last || i+1<b.size()) actual+=(width-used)*(width-used);
    }
    assert(actual==got->cost);
}

int main() {
    verify({},0,0,false);
    verify({3,2,3},6,1,true);
    verify({0,0,0,0},0,1,true);
    verify({1},0,0,false);
    for (unsigned mask=0;mask<(1U<<12);++mask) {
        Words w;
        for (int i=0;i<6;++i) w.push_back((mask>>(2*i))&3);
        for (V width:{0,1,4,7})
            for (V gap:{0,1,2}) {verify(w,width,gap,true);verify(w,width,gap,false);}
    }
    std::mt19937 rng(71277);
    for (int t=0;t<13300;++t) {
        const V scale=t%8 ? 1 : 40000;
        const V width=(rng()%51)*scale, gap=(rng()%6)*scale;
        Words w(rng()%100);
        for (auto& x:w) x=(rng()%(1+std::min<V>(width/scale,t%5==0 ? 2 : 50)))*scale;
        if (t%9==0 && !w.empty()) w[rng()%w.size()]=width+1;
        verify(w,width,gap,t%2);
    }
    bool threw=false;
    try { (void)quadratic_word_wrap({},2000001); }
    catch (const std::invalid_argument&) {threw=true;}
    assert(threw);
    const Words large(100000,1500000);
    const auto t=quadratic_word_wrap(large,2000000,2000000,false);
    assert(t && t->cost==250000000000ULL*large.size() && t->boundaries.size()==large.size()+1);
}
