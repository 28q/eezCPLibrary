#include "../fast/data-structure/SparseInversionEditIndex.hpp"
#include "../daily/data-structure/DynamicInversionCount.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

using Index=SparseInversionEditIndex;
using Record=WeightedInversionRecord;
using Edit=SparseInversionEdit;
using Wide=Index::Wide;
using I=std::int64_t;
using W=std::int32_t;

Wide brute(const std::vector<Record>& a,std::size_t l,std::size_t r) {
    Wide value=0;
    for (auto i=l;i<r;++i) for (auto j=i+1;j<r;++j)
        if (a[i].value>a[j].value) value+=Wide(a[i].weight)*a[j].weight;
    return value;
}
template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}
void controls() {
    const Index empty(std::span<const I>{});
    assert(empty.size()==0&&empty.score()==0&&empty.score_after({})==0&&empty.delta(0,0,{})==0);
    throws<std::out_of_range>([&]{(void)empty.swap_after(0,0);});
    const I values[]{3,1,2,0};
    const Index ind(values);
    assert(ind.score()==5&&ind.get(1)==(Record{1,1}));
    assert(ind.swap_after(0,3)==0&&ind.swap_after(3,0)==0&&ind.swap_after(1,1)==5);
    const Edit repeated[]{{1,{5,1}},{1,{-2,1}}};
    assert(ind.score_after(repeated)==4&&ind.score()==5);
    const Edit rewind[]{{1,{5,2}},{0,{3,1}},{1,{1,1}},{0,{3,1}}};
    assert(ind.score_after(rewind)==5);
    const Edit outside[]{{0,{0,1}}};
    throws<std::out_of_range>([&]{(void)ind.delta(1,3,outside);});
    throws<std::out_of_range>([&]{(void)ind.delta(3,2,{});});
    throws<std::out_of_range>([&]{(void)ind.delta(0,5,{});});
    throws<std::out_of_range>([&]{(void)ind.swap_after(0,8);});

    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const W low=std::numeric_limits<W>::min(),high=std::numeric_limits<W>::max();
    std::vector<Record> a{{hi,low},{hi,high},{lo,low},{lo,high},{0,0},{lo,high}};
    const Index weighted(a);
    assert(weighted.score()==brute(a,0,a.size()));
    const std::vector<Edit> x{{2,{hi,low}},{0,{lo,high}},{5,{hi,high}},{2,{hi,high}}};
    auto b=a;
    for (const auto& e:x) b[e.index]=e.replacement;
    assert(weighted.score_after(x)==brute(b,0,b.size()));
    const auto prev=weighted.get(0);
    a.clear();
    assert(weighted.get(0)==prev);
}

std::size_t wide() {
    constexpr std::size_t n=167000,k=16;
    const auto weight=std::numeric_limits<W>::min();
    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();
    std::vector<Record> a(n,Record{hi,weight});
    std::fill(a.begin()+n/2,a.end(),Record{lo,weight});
    const Index w(a);
    const Wide product=Wide(weight)*weight;
    const Wide original=Wide(n/2)*(n-n/2)*product;
    assert(w.score()==original&&w.score()>std::numeric_limits<I>::max());
    assert(w.swap_after(0,n-1)==original-Wide(n-1)*product);
    std::vector<Edit> e;
    for (std::size_t i=0;i<k;++i) e.push_back({i,{lo,weight}});
    assert(w.score_after(e)==original-Wide(k)*(n-n/2)*product);
    assert(w.delta(0,n/2+100,e)==-Wide(k)*100*product);
    return 4;
}

std::size_t compare_actual_dynamic() {
    std::mt19937_64 rng(222311);
    std::size_t checks=0;
    for (int t=0;t<110;++t) {
        constexpr std::size_t n=180;
        std::vector<I> a(n);
        for (auto& x:a) x=static_cast<I>(rng()%37)-18;
        std::vector<eez::daily::DynamicInversionCount<I>::Candidate> candidates;
        std::vector<std::vector<Edit>> queries;
        for (int j=0;j<100;++j) {
            auto& q=queries.emplace_back();
            for (std::size_t i=0,m=rng()%12;i<m;++i) {
                const auto at=rng()%n;
                const auto x=static_cast<I>(rng()%59)-29;
                q.push_back({at,{x,1}});
                candidates.emplace_back(at,x);
            }
        }
        const Index frozen(a);
        eez::daily::DynamicInversionCount<I> live(a,candidates);
        assert(frozen.score()==live.count());
        for (const auto& q:queries) {
            for (auto e:q) {
                const bool changed=live.set(e.index,e.replacement.value);
                assert(changed);
            }
            assert(frozen.score_after(q)==live.count());
            for (auto e:q) {
                const bool restored=live.set(e.index,a[e.index]);
                assert(restored);
            }
            assert(frozen.score()==live.count());
            ++checks;
        }
    }
    return checks;
}

} // namespace

int main() {
    controls();
    std::size_t checks=wide(),swaps=0;
    std::mt19937_64 rng(222320);
    const auto random_record=[&]() {
        const I x=rng()%5==0?std::numeric_limits<I>::max():rng()%5==0?std::numeric_limits<I>::min():
            static_cast<I>(rng()%23)-11;
        const W w=rng()%5==0?std::numeric_limits<W>::min():rng()%5==0?std::numeric_limits<W>::max():
            static_cast<W>(rng()%33)-16;
        return Record{x,w};
    };
    for (int rep=0;rep<3400;++rep) {
        const auto n=rng()%44;
        std::vector<Record> a(n);
        for (auto& x:a) x=random_record();
        const Index ind(a);
        const auto all=brute(a,0,n);
        assert(ind.score()==all);
        for (int j=0;j<39;++j) {
            auto l=rng()%(n+1),r=rng()%(n+1);
            if (l>r) std::swap(l,r);
            std::vector<Edit> q;
            if (l<r) for (std::size_t i=0,m=(j%5?rng()%30:j%3);i<m;++i)
                q.push_back({l+rng()%(r-l),random_record()});
            auto b=a;
            for (const auto e:q) b[e.index]=e.replacement;
            assert(ind.delta(l,r,q)==brute(b,l,r)-brute(a,l,r));
            assert(ind.score_after(q)==brute(b,0,n));
            ++checks;
        }
        if (n) for (int j=0;j<5;++j) {
            auto b=a;
            const auto u=rng()%n,v=rng()%n;
            std::swap(b[u],b[v]);
            assert(ind.swap_after(u,v)==brute(b,0,n));
            ++swaps;
        }
    }
    const auto old_checks=compare_actual_dynamic();
    std::cout<<checks<<" independent weighted sparse edits, "<<swaps
             <<" swaps, "<<old_checks<<" real DynamicInversionCount comparisons\n";
}
