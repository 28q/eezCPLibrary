#include "../daily/string/WeightedRegularSubsequence.hpp"
#include <array>
#include <cassert>
#include <numeric>
#include <random>
#include <string_view>
using namespace eez::daily;
using I=std::int64_t;
using Z=std::size_t;

void avoid_hard(std::string_view text,std::span<const I> w,I want) {
    const std::array<Z,4> accept={0,1,2,3};
    auto step=[&](Z q,Z i)->std::optional<Z> {
        if (text[i]!="hard"[q]) return q;
        if (q<3) return q+1;
        return std::nullopt;
    };
    auto r=maximum_weight_regular_subsequence(w,4,0,accept,step);
    assert(r && std::accumulate(w.begin(),w.end(),I(0))-r->weight==want);
    Z matched=0;
    for (auto i:r->positions) if (text[i]=="hard"[matched]) ++matched;
    assert(matched<4);
}
int main() {
    const I w1[]={3,2,9,11,7,1},w2[]={3,2,6,9,4,8,7,1},w3[]={1,2,3,4,5,6};
    avoid_hard("hhardh",w1,5); avoid_hard("hhzarwde",w2,4); avoid_hard("hhaarr",w3,0);
    std::mt19937 rng(15027);
    for (int t=0;t<6000;++t) {
        const Z n=rng()%13,k=1+rng()%7,start=rng()%k;
        std::vector<I> w(n);
        for (auto& v:w) v=int(rng()%33)-16;
        std::vector<Z> accept;
        for (Z q=0;q<k;++q) if (rng()&1U) accept.push_back(q);
        std::vector<Z> edges(n*k);
        for (auto& e:edges) e=rng()%(k+1);
        auto step=[&](Z q,Z i)->std::optional<Z> {
            const auto r=edges[i*k+q];
            if (r==k) return std::nullopt;
            return r;
        };
        std::optional<I> best;
        for (unsigned mask=0;mask<(1U<<n);++mask) {
            Z q=start;
            I score=0;
            for (Z i=0;i<n && q<k;++i) if ((mask>>i)&1U) {
                score+=w[i]; q=edges[i*k+q];
            }
            if (std::find(accept.begin(),accept.end(),q)!=accept.end())
                if (!best || score>*best) best=score;
        }
        const auto result=maximum_weight_regular_subsequence(w,k,start,accept,step);
        const auto score=maximum_weight_regular_subsequence(w,k,start,accept,step,false);
        assert(bool(result)==bool(best) && bool(score)==bool(best));
        if (!best) continue;
        assert(result->weight==*best && score->weight==*best && score->positions.empty());
        Z q=start;
        I total=0;
        assert(std::is_sorted(result->positions.begin(),result->positions.end()));
        assert(std::adjacent_find(result->positions.begin(),result->positions.end())==result->positions.end());
        for (auto i:result->positions) {
            assert(i<w.size() && step(q,i));
            total+=w[i];
            q=*step(q,i);
        }
        assert(total==*best && q==result->final_state);
        assert(std::find(accept.begin(),accept.end(),q)!=accept.end());
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const I extreme[]={lo,hi};
    const Z end[]={2};
    const auto chain=[](Z q,Z i)->std::optional<Z>{return q==i?std::optional<Z>(q+1):std::nullopt;};
    const auto result=maximum_weight_regular_subsequence(extreme,3,0,end,chain);
    assert(result && result->weight==-1 && result->positions.size()==2);
    const I overflow[]={hi,1};
    try { maximum_weight_regular_subsequence(overflow,3,0,end,chain); assert(false); }
    catch (const std::overflow_error&) {}
    const std::vector<I> large(300001,2);
    const Z one[]={0};
    const auto run=maximum_weight_regular_subsequence(large,2,0,one,[](Z q,Z){return q^1;},false);
    assert(run && run->weight==600000 && run->positions.empty());
}
