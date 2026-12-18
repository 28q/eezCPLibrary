#include "../daily/algorithm/SubarrayXorEndingIndex.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using Index = eez::daily::SubarrayXorEndingIndex;
using V = Index::Key;
using W = Index::Witness;
static constexpr auto max = std::numeric_limits<V>::max();

static bool order(const W& a,const W& b,bool descending) {
    if (a.value != b.value) return descending ? a.value > b.value : a.value < b.value;
    return std::tie(a.left,a.right) < std::tie(b.left,b.right);
}
static std::vector<W> brute(const std::vector<V>& a,std::size_t r,std::size_t l1,std::size_t l2) {
    std::vector<W> all;
    for (std::size_t l = 0; l < r; ++l) {
        if (r-l < l1 || r-l > l2) continue;
        V v = 0;
        for (auto i = l; i < r; ++i) v ^= a[i];
        all.push_back({v,l,r});
    }
    return all;
}
static void end_check(const Index& idx,const std::vector<V>& a,std::size_t r,
                      std::size_t l1,std::size_t l2,V lo,V hi,bool full) {
    auto all = brute(a,r,l1,l2);
    const auto count = std::count_if(all.begin(),all.end(),[&](auto w) {
        return w.value >= lo && w.value <= hi;
    });
    assert(idx.count_ending(r,l1,l2,lo,hi) == std::size_t(count));
    for (bool desc : {false,true}) {
        std::sort(all.begin(),all.end(),[&](auto x,auto y){return order(x,y,desc);});
        if (full) {
            for (std::size_t k = 0; k < all.size(); ++k)
                assert(idx.kth_ending(r,l1,l2,k,desc) == all[k]);
        } else if (!all.empty()) {
            const auto k = all.size()/2;
            assert(idx.kth_ending(r,l1,l2,k,desc) == all[k]);
            assert(idx.kth_ending(r,l1,l2,0,desc) == all.front());
        }
        assert(!idx.kth_ending(r,l1,l2,all.size(),desc));
    }
}
static void summary_check(const Index& idx,const std::vector<V>& a,
                          std::size_t l1,std::size_t l2,V lo,V hi) {
    Index::Summary expect;
    for (std::size_t r = 0; r <= a.size(); ++r) for (auto w : brute(a,r,l1,l2)) {
        if (w.value < lo || w.value > hi) continue;
        ++expect.count;
        if (!expect.minimum || order(w,*expect.minimum,false)) expect.minimum = w;
        if (!expect.maximum || order(w,*expect.maximum,true)) expect.maximum = w;
    }
    assert(idx.summarize(l1,l2,lo,hi) == expect);
}
int main() {
    for (int code = 0; code < 4096; ++code) {
        std::vector<V> a(6);
        int v = code;
        for (auto& x : a) { x = v%4; v /= 4; }
        const Index idx(a);
        for (std::size_t l1 = 1; l1 <= 7; ++l1)
            for (std::size_t l2 = l1; l2 <= 7; ++l2) {
                for (std::size_t r = 0; r <= a.size(); ++r)
                    end_check(idx,a,r,l1,l2,code%5,(code/5)%5,true);
                summary_check(idx,a,l1,l2,code%5,(code/5)%5);
            }
    }
    std::mt19937_64 rng(918265);
    const V special[] = {0,0,1,2,V(1)<<63,(V(1)<<63)-1,max-1,max};
    for (int trial = 0; trial < 320; ++trial) {
        std::vector<V> a(rng()%61);
        for (auto& x : a) x = trial%2 ? rng() : special[rng()%8];
        const Index idx(a);
        for (int q = 0; q < 80; ++q) {
            const auto r = rng()%(a.size()+1);
            const auto l1 = 1+rng()%(a.size()+2), l2 = l1+rng()%(a.size()+2);
            const auto lo = q%3 ? special[rng()%8] : rng(), hi = q%4 ? special[rng()%8] : max;
            end_check(idx,a,r,l1,l2,lo,hi,false);
            if (q%11 == 0) summary_check(idx,a,l1,l2,lo,hi);
        }
    }
    const std::vector<V> sample{5,1,5,9};
    assert(Index(sample).summarize(1,sample.size()).maximum->value == 13);
    const Index empty({});
    assert(empty.size() == 0 && empty.count_ending(0,1,1) == 0);
    bool bad = false;
    try { (void)empty.count_ending(1,1,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)empty.summarize(0,1); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    constexpr std::size_t n = 250000;
    const std::vector<V> zeros(n,0);
    const Index idx(zeros);
    assert(idx.summarize(1,n).count == V(n)*(n+1)/2);
    assert((idx.kth_ending(n,1,n,n-1) == W{0,n-1,n}));
    assert((idx.summarize(1,n).maximum == W{0,0,1}));
    assert(idx.summarize(1,n,1,max).count == 0);
    std::vector<V> mixed(20000);
    for (auto& x : mixed) x = rng();
    const Index large(mixed);
    for (int t = 0; t < 200; ++t) {
        const auto r = 25+rng()%(mixed.size()-24);
        end_check(large,mixed,r,1,25,special[t%8],max,true);
    }
}
