#include "../daily/data-structure/OnlineRangeRecordIndex.hpp"

#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <random>
#include <vector>

using I = std::int64_t;
template<class Less>
static void check(const eez::daily::OnlineRangeRecordIndex<I,Less>& t, const std::vector<I>& a,
                  std::size_t l, std::size_t r, Less less, bool all) {
    using Index = eez::daily::OnlineRangeRecordIndex<I,Less>;
    for (int d = 0; d < 2; ++d) for (int w = 0; w < 2; ++w) {
        const auto dir = d ? Index::Direction::backward : Index::Direction::forward;
        const auto ties = w ? Index::Ties::weak : Index::Ties::strict;
        std::vector<std::size_t> rec;
        for (std::size_t off = 0; off < r-l; ++off) {
            const auto i = d ? r-1-off : l+off;
            bool good = true;
            // Check against every preceding element, not a running extremum.
            for (std::size_t j = 0; j < off && good; ++j) {
                const auto earlier = d ? r-1-j : l+j;
                good = w ? !less(a[i],a[earlier]) : less(a[earlier],a[i]);
            }
            if (good) rec.push_back(i);
        }
        const auto p = t.profile(l,r,dir,ties);
        assert(p.count == rec.size());
        if (rec.empty()) assert(!p.last);
        else {
            assert(p.last == rec.back());
            if (all) {
                for (std::size_t k = 0; k < rec.size(); ++k) assert(t.kth(l,r,k,dir,ties) == rec[k]);
            } else assert(t.kth(l,r,rec.size()/2,dir,ties) == rec[rec.size()/2]);
        }
        assert(!t.kth(l,r,rec.size(),dir,ties));
        assert(!t.kth(l,r,std::numeric_limits<std::size_t>::max(),dir,ties));
    }
}
template<class Less>
static void random_checks(Less less) {
    std::mt19937_64 rng(195438);
    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};
    for (int trial = 0; trial < 160; ++trial) {
        const std::size_t n = 1 + rng()%110;
        std::vector<I> a(n);
        for (auto& x : a) x = vals[rng()%9];
        eez::daily::OnlineRangeRecordIndex<I,Less> t(a,less,trial%2 ? 0 : 1+rng()%(n+8));
        for (int q = 0; q < 420; ++q) {
            if (rng()%2) {
                const auto i = rng()%n;
                const auto x = vals[rng()%9];
                t.set(i,x);
                a[i] = x;
                assert(t.get(i) == x);
            }
            auto l = rng()%(n+1), r = rng()%(n+1);
            if (l > r) std::swap(l,r);
            check(t,a,l,r,less,false);
        }
    }
}
int main() {
    using Index = eez::daily::OnlineRangeRecordIndex<I>;
    assert(Index({}).profile(0,0).count == 0);
    bool bad = false;
    try { (void)Index({}).kth(0,1,0); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { Index({}).set(0,5); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    for (int code = 0; code < 2187; ++code) {
        std::vector<I> a(7);
        int x = code;
        for (auto& v : a) { v = x%3; x /= 3; }
        for (std::size_t b = 1; b <= 8; ++b) {
            Index t(a,{},b);
            for (std::size_t l = 0; l <= a.size(); ++l)
                for (std::size_t r = l; r <= a.size(); ++r) check(t,a,l,r,std::less<>{},true);
        }
    }
    const auto sample = [](std::vector<I> a, const std::vector<std::size_t>& expected) {
        Index t(a);
        for (std::size_t i = 0; i < a.size(); ++i)
            assert(t.profile(i+1,a.size()).count == expected[i]);
    };
    sample({2,1,4,3,5},{3,2,2,1,0});
    sample({1,2,3,4},{3,2,1,0});
    sample({1,9,6,5,2,7,10,4,8,3},{2,3,3,3,2,1,2,1,1,0});
    random_checks(std::less<>{});
    random_checks(std::greater<>{});
    random_checks([](I a,I b) { return (a > 0) < (b > 0); }); // equivalence classes
    constexpr std::size_t n = 150001;
    std::vector<I> a(n);
    for (std::size_t j = 0; j < n; ++j) a[j] = j/2;
    Index t(a);
    assert(t.profile(0,n).count == (n+1)/2);
    assert(t.kth(0,n,4800) == 9600);
    assert(t.profile(0,n,Index::Direction::backward,Index::Ties::weak).count == 1);
    t.set(0,std::numeric_limits<I>::max());
    assert(t.profile(0,n).count == 1 && t.get(0) == std::numeric_limits<I>::max());
    eez::daily::OnlineRangeRecordIndex<bool> bits({false,true,false,true});
    bits.set(0,true);
    assert(bits.get(0) && bits.profile(0,4).count == 1);
}
