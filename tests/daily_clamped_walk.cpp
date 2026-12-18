#include "../daily/data-structure/ClampedWalkIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using W=eez::daily::ClampedWalkIndex;
using U=W::Value;
using Step=W::Step;
using B=W::Bounds;
constexpr U max=std::numeric_limits<U>::max();
std::mt19937_64 rng(73590);
int pick(int n) { return static_cast<int>(rng()%n); }
U until(U cap) { return cap==max?rng():rng()%(cap+1); }
Step random_step(U c) {
    U a=until(c),b=until(c);
    if(a>b) std::swap(a,b);
    return {pick(8)?until(c):max,pick(2)?W::Direction::add:W::Direction::subtract,
            pick(3)?std::optional<B>(B{a,b}):std::nullopt};
}

U apply(U c,U x,const Step& s) {
    if(s.direction==W::Direction::add) {
        if(s.amount<=c-x) x+=s.amount;
        else x=c;
    } else {
        if(s.amount<=x) x-=s.amount;
        else x=0;
    }
    if(s.bounds) {
        if(x<s.bounds->lo) x=s.bounds->lo;
        if(x>s.bounds->hi) x=s.bounds->hi;
    }
    return x;
}
U replay(U c,std::vector<Step> const& a,int l,int r,U x) {
    for(int i=l;i<r;++i) x=apply(c,x,a[i]);
    return x;
}
template<class F>
std::optional<B> inverse(U cap,B range,F f) {
    if (f(cap)<range.lo || f(0)>range.hi) return std::nullopt;
    U lo=0,hi=cap;
    while(lo<hi) {
        U x=lo+(hi-lo)/2;
        if (f(x)>=range.lo) hi=x;
        else lo=x+1;
    }
    const U first=lo;
    if(f(first)>range.hi) return std::nullopt;
    hi=cap;
    while(lo<hi) {
        U d=hi-lo,x=lo+d/2+d%2;
        if(f(x)<=range.hi) lo=x;
        else hi=x-1;
    }
    return B{first,lo};
}
void exhaustive() {
    for(U c=0;c<=7;++c) {
        std::vector<Step> all;
        for(U a=0;a<=c+2;++a) for(U l=0;l<=c;++l) for(U r=l;r<=c;++r)
            for(auto d:{W::Direction::add,W::Direction::subtract}) all.push_back({a,d,B{l,r}});
        std::vector<W::Transfer> transfer;
        for (const auto& e:all) transfer.push_back(W::single(c,e));
        for (std::size_t i=0;i<all.size();++i) for (std::size_t j=0;j<all.size();++j) {
            auto composed=transfer[i].then(transfer[j]);
            for(U x=0;x<=c;++x) assert(composed.apply(x)==apply(c,apply(c,x,all[i]),all[j]));
            if((i+j)%17==0) {
                U a=until(c),b=until(c);
                if(a>b) std::swap(a,b);
                std::optional<B> ref;
                for(U x=0;x<=c;++x) {
                    auto y=apply(c,apply(c,x,all[i]),all[j]);
                    if(a<=y && y<=b) {
                        if(!ref) ref=B{x,x};
                        else ref->hi=x;
                    }
                }
                assert(composed.preimage({a,b})==ref);
            }
        }
    }
}
void updates() {
    for(int t=0;t<420;++t) {
        U c=t%4==0?max:t%4==1?rng():pick(50);
        int n=pick(170);
        std::vector<Step> a(n);
        for(auto& step:a) step=random_step(c);
        W ds(c,a);
        for(int q=0;q<520;++q) {
            if(n && q%3==0) {
                int i=pick(n);
                ds.set(i,a[i]=random_step(c));
            }
            int l=pick(n+1),r=pick(n+1);
            if(l>r) std::swap(l,r);
            U x=until(c);
            auto z=ds.query(l,r);
            auto f=[&](auto k){return replay(c,a,l,r,k);};
            assert(z.apply(x)==f(x));
            assert((z.image()==B{f(0),f(c)}));
            if(q%8==0) {
                U a=until(c),b=until(c);
                if(a>b) std::swap(a,b);
                assert(z.preimage({a,b})==inverse(c,{a,b},f));
            }
            if(q%21==0) {
                int m=l+pick(r-l+1);
                const auto y=ds.query(l,m).then(ds.query(m,r));
                assert(y.apply(x)==z.apply(x));
            }
        }
    }
}
void edges() {
    constexpr U sign=U{1}<<63;
    auto neg=Step::shift(std::numeric_limits<std::int64_t>::min());
    assert(neg.amount==sign && neg.direction==W::Direction::subtract);
    auto sub=W::single(max,neg);
    auto sat=W::single(max,Step{max,W::Direction::add,std::nullopt});
    assert(sub.apply(max)==max-sign && sat.apply(0)==max);
    assert((sat.preimage({max,max})==B{0,max}));
    assert(!sat.preimage({0,max-1}));
    std::vector<Step> big;
    for(int i=0;i<110000;++i) {
        big.push_back(Step::shift(1));
        big.push_back(Step::shift(-1));
    }
    W ds(max,big);
    assert(ds.all().apply(max)==max-1 && ds.all().apply(0)==0);
    ds.set(big.size()-1,Step::shift(0,B{2,5}));
    assert(ds.all().apply(max)==5 && ds.all().apply(0)==2);
    assert((ds.all().preimage({2,2})==B{0,1}));
    auto id=W::Transfer::identity(max);
    assert(id.apply(max)==max && id.apply(0)==0);
    bool bad=false;
    try { (void)id.then(W::Transfer::identity(3)); } catch(const std::invalid_argument&) { bad=true; }
    assert(bad);
}
int main(){ exhaustive(); updates(); edges(); }
