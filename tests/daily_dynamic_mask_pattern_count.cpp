#include "../daily/data-structure/DynamicMaskPatternCount.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>

using eez::daily::DynamicMaskPatternCount;
using U = std::uint64_t;
using Mask = std::uint32_t;
constexpr U top = std::numeric_limits<U>::max();

void check(const DynamicMaskPatternCount& ds,const std::vector<U>& freq,
           Mask require,Mask allow,U k) {
    U count = 0;
    std::optional<Mask> wanted;
    for (Mask m = 0; m < freq.size(); ++m) if ((m&require)==require && (m&allow)==m) {
        if (!wanted && k >= count && k-count < freq[m]) wanted = m;
        count += freq[m];
    }
    assert(ds.count(require,allow) == count && ds.kth(require,allow,k) == wanted);
    const auto fixed = ds.universe_mask() & ~(require^allow);
    if ((require&allow) == require) assert(ds.count_intersection(fixed,require) == count);
}

int main() {
    for (unsigned bits = 0; bits <= 8; ++bits) {
        const Mask n = Mask{1} << bits;
        std::vector<U> freq(n);
        for (Mask x = 0; x < n; ++x) freq[x] = (x*x+7*x+3)%11;
        DynamicMaskPatternCount bulk(bits,freq), incremental(bits);
        for (Mask x = 0; x < n; ++x) incremental.insert(x,freq[x]);
        assert(bulk.size() == incremental.size());
        for (Mask low = 0; low < n; ++low) for (Mask high = 0; high < n; ++high) {
            check(bulk,freq,low,high,(low+3*high)%29);
            check(incremental,freq,low,high,(low*high)%31);
        }
    }

    std::mt19937 gen(4638491);
    for (unsigned trial = 0; trial < 350; ++trial) {
        const unsigned bits = trial%11;
        const Mask n = Mask{1} << bits;
        std::vector<U> freq(n);
        DynamicMaskPatternCount ds(bits);
        for (int step = 0; step < 130; ++step) {
            const Mask x = gen()%n;
            const U copies = gen()%12;
            if (step%3 != 0) {
                ds.insert(x,copies);
                freq[x] += copies;
            } else {
                const bool expected = freq[x] >= copies;
                assert(ds.erase(x,copies) == expected);
                if (expected) freq[x] -= copies;
            }
            assert(ds.frequency(x) == freq[x]);
            const Mask a = gen()%n, b = gen()%n;
            check(ds,freq,a,b|a,gen()%400);
            check(ds,freq,a&b,b,gen()%400);
            if (step%11 == 0) {
                check(ds,freq,0,a,0);
                check(ds,freq,a,n-1,0);
                assert(ds.count_subsets(a) == ds.count(0,a));
                assert(ds.count_supersets(a) == ds.count(a,n-1));
            }
        }
    }

    std::vector<U> large(256);
    large[255] = top-8;
    large[2] = 3;
    large[15] = 2;
    large[128] = 3;
    DynamicMaskPatternCount wide(8,large);
    assert(wide.size() == top);
    for (Mask low = 0; low < 256; ++low) for (Mask high = 0; high < 256; ++high)
        check(wide,large,low,high,top-1);
    try { wide.insert(0); assert(false); }
    catch (const std::overflow_error&) {}
    assert(wide.size() == top && wide.frequency(0) == 0);
    assert(wide.erase(255,top-8) && wide.size() == 8);
    assert(!wide.erase(2,4) && wide.count_supersets(2) == 5);
    wide.insert(0,top-8);
    assert(wide.kth(0,255,top-1) == 128);
    assert(!wide.kth(0,255,top));
    assert(wide.count_intersection(3,4) == 0);
    try { (void)wide.count(256,255); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)DynamicMaskPatternCount(23); assert(false); }
    catch (const std::invalid_argument&) {}

    DynamicMaskPatternCount high(18);
    high.insert((Mask{1}<<18)-1,41);
    high.insert(0,17);
    assert(high.count_subsets(0) == 17 && high.count_supersets(1) == 41);
    assert(high.kth(0,high.universe_mask(),17) == high.universe_mask());
}
