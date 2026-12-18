#include "../daily/data-structure/DynamicRangeXorBasis.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using eez::daily::DynamicRangeXorBasis;
int main() {
    using Small = std::uint8_t;
    std::mt19937 gen(70135811);
    for (unsigned run = 0; run < 500; ++run) {
        const std::size_t n = run % 65;
        const std::size_t block = 1 + gen() % 17;
        std::vector<Small> a(n);
        const unsigned alphabet = 1u << (run % 9);
        for (auto& x : a) x = gen() % alphabet;
        DynamicRangeXorBasis<Small> ds(a, block);
        for (int iteration = 0; iteration < 90; ++iteration) {
            if (n && gen() % 3 == 0) {
                const auto i = gen() % n;
                ds.set(i, a[i] = gen() % alphabet);
                assert(ds.get(i) == a[i]);
            }
            std::size_t l = gen() % (n + 1), r = gen() % (n + 1);
            if (l > r) std::swap(l, r);
            if (iteration % 3 == 0) r = std::min(r, l + 9);
            const Small seed = gen();
            const auto result = ds.query(l, r);
            std::array<std::uint64_t, 256> dp{};
            dp[seed] = 1;
            for (std::size_t i = l; i < r; ++i) {
                const auto before = dp;
                for (unsigned v = 0; v < dp.size(); ++v) {
                    // For long intervals propagate existence only to avoid count overflow.
                    dp[v] = (r - l < 63) ? before[v] + before[v ^ a[i]]
                                         : bool(before[v] || before[v ^ a[i]]);
                }
            }
            unsigned k = 0;
            for (unsigned v = 0; v < dp.size(); ++v) {
                assert(result.count_less(v, seed) == k);
                assert(result.contains(v ^ seed) == (dp[v] != 0));
                auto exponent = result.multiplicity_exponent(v, seed);
                assert(bool(exponent) == (dp[v] != 0));
                if (dp[v]) {
                    assert(*exponent == r - l - result.rank());
                    if (r - l < 63) assert(dp[v] == (std::uint64_t{1} << *exponent));
                    assert(result.kth(k++, seed) == v);
                }
            }
            assert(k == (1u << result.rank()));
            if (k < 256) assert(!result.kth(k, seed));
            assert(result.minimum(seed) == result.kth(0, seed));
            assert(result.maximum(seed) == result.kth(k - 1, seed));
        }
    }
    using Wide = std::uint64_t;
    constexpr Wide top = std::numeric_limits<Wide>::max();
    std::vector<Wide> powers(64);
    for (int b = 0; b < 64; ++b) powers[b] = Wide{1} << b;
    DynamicRangeXorBasis<Wide> full(powers, 7);
    auto all = full.query(0, 64);
    for (Wide x : std::array<Wide, 7>{0, 1, 2, top / 2, top / 2 + 1, top - 1, top}) {
        assert(all.kth(x, top) == x);
        assert(all.count_less(x, top) == x);
    }
    full.set(63, 1);
    all = full.query(0, 64);
    assert(all.rank() == 63 && all.kth(0, top) == top / 2 + 1);
    assert(all.count_less(top, top) == top / 2 && all.multiplicity_exponent(top, top) == 1);
    assert(all.count_less(top / 2, top) == 0);
    assert(!all.kth(top / 2 + 1));
    const DynamicRangeXorBasis<Wide> huge_block(powers, std::numeric_limits<std::size_t>::max());
    assert(huge_block.query(1, 64).rank() == 63);
    const DynamicRangeXorBasis<std::uint16_t> narrow({65535}, 1);
    assert(narrow.query(0, 1).maximum() == 65535);
    const DynamicRangeXorBasis<Wide> empty({});
    assert(empty.query(0, 0).kth(0, top) == top);
    try {
        (void)empty.query(1, 1);
        assert(false);
    } catch (const std::out_of_range&) {}
    try {
        full.set(64, 12);
        assert(false);
    } catch (const std::out_of_range&) {}
    try {
        (void)DynamicRangeXorBasis<Wide>({}, 0);
        assert(false);
    } catch (const std::invalid_argument&) {}

    std::vector<Wide> large(120000, 0);
    for (int b = 0; b < 64; ++b) large[1000 * b] = Wide{1} << b;
    DynamicRangeXorBasis<Wide> long_range(std::move(large));
    assert(long_range.query(0, 120000).maximum() == top);
    long_range.set(63000, 0);
    assert(long_range.query(0, 120000).maximum() == top / 2);
}
