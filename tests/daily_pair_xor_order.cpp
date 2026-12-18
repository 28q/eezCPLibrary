#include "../daily/algorithm/PairXorOrder.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <tuple>
#include <vector>

using eez::daily::PairXorOrder;
using U=std::uint64_t;
std::mt19937_64 rng(914943);
int pick(int n) { return static_cast<int>(rng()%n); }

template<class X>
auto pairs(const std::vector<X>& a) {
    using W=typename PairXorOrder<X>::Witness;
    std::vector<W> out;
    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=i+1;j<a.size();++j) {
        const auto x=static_cast<X>(a[i]^a[j]);
        if(a[i]<=a[j]) out.push_back({x,i,j});
        else out.push_back({x,j,i});
    }
    std::sort(out.begin(),out.end(),[&](W x,W y) {
        return std::tie(x.xor_value,a[x.first],a[x.second],x.first,x.second)<
               std::tie(y.xor_value,a[y.first],a[y.second],y.first,y.second);
    });
    return out;
}
void exhaustive() {
    using X=unsigned char;
    for(int code=0;code<4096;++code) {
        std::vector<X> a(6);
        for(int i=0,j=code;i<6;++i,j/=4) a[i]=j%4;
        PairXorOrder<X> ds(a);
        const auto ref=pairs(a);
        assert(ds.size()==ref.size() && !ds.kth(ds.size()) && !ds.kth_pair(ds.size()));
        for(std::size_t k=0;k<ref.size();++k) {
            assert(ds.kth(k)==ref[k].xor_value);
            assert(ds.kth_pair(k)==ref[k]);
        }
        for(int x=0;x<6;++x) {
            const auto lt=std::count_if(ref.begin(),ref.end(),[&](auto p){return p.xor_value<x;});
            const auto le=std::count_if(ref.begin(),ref.end(),[&](auto p){return p.xor_value<=x;});
            assert(ds.count_below(x)==static_cast<U>(lt));
            assert(ds.count_at_most(x)==static_cast<U>(le));
        }
    }
}
void randomized() {
    constexpr U max=std::numeric_limits<U>::max();
    for(int t=0;t<950;++t) {
        std::vector<U> a(pick(105));
        auto val=[&]() {
            int k=pick(10);
            if(k==0) return U{0};
            if(k==1) return max;
            if(k==2) return U{1}<<pick(64);
            if(k==3) return U{1}<<63;
            if(k<=5) return rng();
            return U(pick(300))^((t%2)?(U{1}<<63):U{0});
        };
        for(auto& x:a) x=val();
        PairXorOrder<U> ds(a);
        const auto ref=pairs(a);
        assert(ds.size()==ref.size() && !ds.kth(ds.size()) && !ds.kth_pair(ds.size()));
        for(int q=0;q<120;++q) {
            const U x=q%2==0 && !ref.empty()?ref[pick(ref.size())].xor_value:val();
            const U y=val();
            U before=0,through=0,in=0;
            for(auto w:ref) {
                before+=w.xor_value<x; through+=w.xor_value<=x;
                in+=(x<=w.xor_value && w.xor_value<=y);
            }
            assert(ds.count_below(x)==before && ds.count_at_most(x)==through && ds.count_between(x,y)==in);
            if(!ref.empty()) {
                int k=pick(ref.size());
                assert(ds.kth(k)==ref[k].xor_value && ds.kth_pair(k)==ref[k]);
            }
        }
    }
}
void edges() {
    constexpr U max=std::numeric_limits<U>::max();
    const std::vector<U> b{0,max,max,0};
    PairXorOrder<U> ds(b);
    assert(ds.count_below(max)==2 && ds.count_at_most(max)==6);
    assert((ds.kth_pair(5)==PairXorOrder<U>::Witness{max,3,2}));
    constexpr U n=250000;
    const std::vector<U> flat(n,max);
    PairXorOrder<U> same(flat);
    const U count=n*(n-1)/2;
    assert(same.count_at_most(0)==count && same.count_below(0)==0);
    assert((same.kth_pair(count-1)==PairXorOrder<U>::Witness{0,n-2,n-1}));
    std::vector<U> chaos(200000);
    for(auto& x:chaos) x=rng();
    PairXorOrder<U> big(chaos);
    const auto k=big.size()/2;
    const auto witness=big.kth_pair(k);
    assert(witness && witness->first!=witness->second);
    assert((chaos[witness->first]^chaos[witness->second])==witness->xor_value);
    assert(chaos[witness->first]<=chaos[witness->second]);
    assert(big.count_below(witness->xor_value)<=k && k<big.count_at_most(witness->xor_value));
}
int main(){ exhaustive(); randomized(); edges(); }
