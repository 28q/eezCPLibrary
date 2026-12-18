#include "../daily/string/SequenceInterleaving.hpp"
#include <bit>
#include <cassert>
#include <random>
#include <string>
#include <string_view>
using namespace eez::daily;
using Z=std::size_t;
using U=std::uint64_t;

template<class T>
void check(const T& a,const T& b,const T& target) {
    const auto n=a.size(),m=b.size();
    U count=0;
    std::optional<Z> changes;
    if (n+m==target.size()) for (unsigned mask=0;mask<(1U<<(n+m));++mask) {
        if (Z(std::popcount(mask))!=m) continue;
        Z i=0,j=0,delta=0;
        bool ok=true;
        for (Z k=0;k<n+m;++k) {
            const auto s=(mask>>k)&1U;
            if ((s?b[j++]:a[i++])!=target[k]) {ok=false;break;}
            if (k && s!=((mask>>(k-1))&1U)) ++delta;
        }
        if (ok) {
            ++count;
            if (!changes || delta<*changes) changes=delta;
        }
    }
    auto out=sequence_interleaving(a,b,target);
    auto compact=sequence_interleaving(a,b,target,false);
    assert(!out.overflow && out.embeddings==count && out.min_switches==changes);
    assert(!compact.overflow && compact.embeddings==count && compact.min_switches==changes && compact.source.empty());
    if (!changes) { assert(out.source.empty()); return; }
    assert(out.source.size()==n+m);
    Z i=0,j=0,delta=0;
    for (Z k=0;k<n+m;++k) {
        const auto s=out.source[k];
        assert(s<=1 && (s?j<m:i<n));
        assert((s?b[j++]:a[i++])==target[k]);
        if (k && s!=out.source[k-1]) ++delta;
    }
    assert(i==n && j==m && delta==*changes);
}
int main() {
    using namespace std::literals;
    check("aabcc"sv,"dbbca"sv,"aadbbcbcac"sv);
    check("aabcc"sv,"dbbca"sv,"aadbbbaccc"sv);
    check(""sv,""sv,""sv);
    assert(sequence_interleaving("aabcc"sv,"dbbca"sv,"aadbbcbcac"sv).embeddings>0);
    assert(!sequence_interleaving("aabcc"sv,"dbbca"sv,"aadbbbaccc"sv).embeddings);
    std::mt19937 rng(81193);
    for (int t=0;t<6100;++t) {
        std::vector<int> a(rng()%8),b(rng()%8),target;
        for (auto& x:a) x=int(rng()%4)-2;
        for (auto& x:b) x=int(rng()%4)-2;
        for (Z i=0,j=0;i<a.size() || j<b.size();) {
            if (i<a.size() && (j==b.size() || rng()%2)) target.push_back(a[i++]);
            else target.push_back(b[j++]);
        }
        if (!target.empty() && t%3==0) target[rng()%target.size()]=int(rng()%5)-2;
        if (t%31==0) target.push_back(100);
        check(a,b,target);
    }
    auto exact=sequence_interleaving(std::string(33,'a'),std::string(34,'a'),std::string(67,'a'));
    assert(!exact.overflow && exact.embeddings==14226520737620288370ULL && exact.min_switches==1);
    auto wide=sequence_interleaving(std::string(34,'a'),std::string(34,'a'),std::string(68,'a'));
    assert(wide.overflow && wide.embeddings==std::numeric_limits<U>::max() && wide.min_switches==1);
    auto stress=sequence_interleaving(std::string(1200,'a'),std::string(1200,'a'),std::string(2400,'a'));
    assert(stress.overflow && stress.min_switches==1 && stress.source.size()==2400);
    auto thin=sequence_interleaving(std::string("b"),std::string(200000,'a'),
                                    std::string(200000,'a')+"b",false);
    assert(thin.embeddings==1 && thin.min_switches==1 && thin.source.empty());
}
