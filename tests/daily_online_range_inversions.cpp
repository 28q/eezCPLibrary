#include "../daily/data-structure/OnlineRangeInversions.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using Inv = eez::daily::OnlineRangeInversions;
using Key = Inv::Key;
using Count = Inv::Count;
static constexpr auto low = std::numeric_limits<Key>::min(), high = std::numeric_limits<Key>::max();

static Count brute(const std::vector<Key>& a, std::size_t l, std::size_t r) {
    Count count = 0;
    for (auto j = l; j < r; ++j)
        for (auto i = l; i < j; ++i) count += a[i] > a[j];
    return count;
}
static void all_ranges(const Inv& t,const std::vector<Key>& a) {
    for (std::size_t l = 0; l <= a.size(); ++l)
        for (auto r = l; r <= a.size(); ++r) assert(t.count(l,r) == brute(a,l,r));
}
int main() {
    all_ranges(Inv({}),{});
    bool bad = false;
    try { (void)Inv({}).count(0,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    const std::vector<Inv::Assignment> invalid{{2,5}};
    try { (void)Inv({0,0},invalid); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::vector<Inv::Assignment> ternary;
    for (std::size_t i = 0; i < 5; ++i) for (Key k : {low,Key(0),high}) ternary.emplace_back(i,k);
    for (int code = 0; code < 243; ++code) {
        int x = code;
        std::vector<Key> a(5);
        for (auto& v : a) { v = x%3 == 0 ? low : x%3 == 1 ? 0 : high; x /= 3; }
        for (std::size_t b = 1; b <= 6; ++b) {
            Inv t(a,ternary,b);
            all_ranges(t,a);
            for (auto [i,k] : ternary) {
                const auto old = a[i];
                assert(t.set(i,k));
                a[i] = k;
                all_ranges(t,a);
                assert(t.set(i,old));
                a[i] = old;
            }
        }
    }

    std::mt19937_64 rng(43358);
    const Key keys[] = {low,low+1,-3,-2,0,0,1,3,high-1,high};
    for (int trial = 0; trial < 670; ++trial) {
        const auto n = 1 + rng()%145;
        std::vector<Key> a(n);
        for (auto& x : a) x = keys[rng()%10];
        std::vector<Inv::Assignment> edits;
        for (int t = 0; t < 140; ++t) edits.emplace_back(rng()%n,keys[rng()%10]);
        Inv inv(a,edits,trial%4 ? rng()%(n+2) : 0);
        assert(!inv.set(0,874) && inv.get(0) == a[0]);
        for (auto [i,x] : edits) {
            assert(inv.set(i,x) && inv.get(i) == x);
            a[i] = x;
            for (int j = 0; j < 4; ++j) {
                auto l = rng()%(n+1), r = rng()%(n+1);
                if (r < l) std::swap(l,r);
                assert(inv.count(l,r) == brute(a,l,r));
            }
            if (i%27 == 0) assert(inv.count(0,n) == brute(a,0,n));
        }
    }
    constexpr std::size_t n = 100001;
    const std::vector<Inv::Assignment> edits{{1,low},{1,high},{n-1,low},{n-1,high}};
    std::vector<Key> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = Key(n-i);
    Inv inv(a,edits);
    constexpr Count total = Count(n)*(n-1)/2;
    assert(inv.count(0,n) == total);
    assert(inv.set(1,low) && inv.count(0,n) == total-(n-2));
    assert(inv.set(1,high) && inv.count(0,n) == total-1);
    assert(inv.set(n-1,high) && inv.count(0,n) == total-n);
    assert(inv.set(n-1,low) && inv.count(0,n) == total-1);
    assert(inv.count(n-9005,n-1) == Count(9004)*9003/2);
}
