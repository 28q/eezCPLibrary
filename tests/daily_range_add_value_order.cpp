#include "../daily/data-structure/RangeAddValueOrder.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using eez::daily::RangeAddValueOrder;
using I = std::int64_t;
constexpr I low = std::numeric_limits<I>::min();
constexpr I high = std::numeric_limits<I>::max();
int main() {
    std::mt19937_64 gen(7572223);
    const auto value = [&] {
        switch (gen() % 5) {
            case 0: return low + static_cast<I>(gen() % 30);
            case 1: return high - static_cast<I>(gen() % 30);
            case 2: return std::bit_cast<I>(gen());
            default: return static_cast<I>(gen() % 101) - 50;
        }
    };
    for (unsigned t = 0; t < 380; ++t) {
        const std::size_t n = t % 83;
        std::vector<I> a(n);
        for (auto& x : a) x = value();
        RangeAddValueOrder ds(a, t % 18);
        for (int iter = 0; iter < 90; ++iter) {
            auto l = gen() % (n + 1), r = gen() % (n + 1);
            if (l > r) std::swap(l, r);
            if (iter % 7 == 0) l = 0, r = n;
            if (iter % 2 == 0) {
                I d = value();
                bool rejected = false, expected = false;
                for (auto i = l; i < r; ++i)
                    expected |= (d > 0 && a[i] > high - d) || (d < 0 && a[i] < low - d);
                try { ds.add(l, r, d); }
                catch (const std::overflow_error&) { rejected = true; }
                assert(rejected == expected);
                if (!rejected) for (auto i = l; i < r; ++i) a[i] += d;
                for (std::size_t i = 0; i < n; ++i) assert(ds.get(i) == a[i]);
            }
            I lo = value(), hi = value();
            if (lo > hi && iter % 4 != 0) std::swap(lo, hi);
            std::vector<I> sorted;
            std::size_t count = 0;
            std::optional<std::size_t> first;
            for (auto i = l; i < r; ++i) {
                sorted.push_back(a[i]);
                if (lo <= a[i] && a[i] <= hi) {
                    ++count;
                    if (!first) first = i;
                }
            }
            std::sort(sorted.begin(), sorted.end());
            assert(ds.count_band(l, r, lo, hi) == count);
            assert(ds.count_less(l, r, lo) ==
                static_cast<std::size_t>(std::lower_bound(sorted.begin(), sorted.end(), lo) - sorted.begin()));
            assert(ds.first_in_band(l, r, lo, hi) == first);
            auto k = gen() % (r - l + 1);
            if (k == sorted.size()) assert(!ds.kth(l, r, k));
            else assert(ds.kth(l, r, k) == sorted[k]);
        }
    }

    // Translate all the way across the signed domain before materializing.
    RangeAddValueOrder across({low, low + 1, low + 2, low + 3}, 4);
    across.add(0, 4, high);
    across.add(0, 4, high - 3);
    assert(across.kth(0, 4, 0) == high - 4);
    assert(across.kth(0, 4, 3) == high - 1);
    across.add(1, 2, low);
    assert(across.get(1) == -4);
    across.add(0, 4, low + 4);
    assert(across.get(1) == low);
    assert(across.count_band(0, 4, low, high) == 4);
    assert(across.first_in_band(0, 4, low, low) == 1);
    try { across.add(0, 4, -1); assert(false); }
    catch (const std::overflow_error&) {}
    assert(across.kth(0, 4, 0) == low);
    assert(across.kth(0, 4, 3) == 2);

    RangeAddValueOrder atomic({0, 1, 2, 3, 4, high}, 2);
    try { atomic.add(0, 6, 1); assert(false); }
    catch (const std::overflow_error&) {}
    assert(atomic.get(0) == 0 && atomic.get(5) == high);
    try { atomic.add(1, 6, 1); assert(false); }
    catch (const std::overflow_error&) {}
    assert(atomic.get(1) == 1);
    try { (void)atomic.count_band(2, 1, 4, 3); assert(false); }
    catch (const std::out_of_range&) {}

    // Projection: prefix sums under point changes; first integral equal-sum cut.
    std::vector<I> a(80), prefix(81);
    RangeAddValueOrder cuts(prefix);
    for (int iter = 0; iter < 1500; ++iter) {
        const auto i = gen() % a.size();
        const I d = static_cast<I>(gen() % 41) - 20;
        a[i] += d;
        cuts.add(i + 1, cuts.size(), d);
        for (std::size_t j = 0; j < a.size(); ++j) prefix[j + 1] = prefix[j] + a[j];
        if (prefix.back() % 2) continue;
        auto it = std::find(prefix.begin() + 1, prefix.end() - 1, prefix.back() / 2);
        auto got = cuts.first_in_band(1, a.size(), prefix.back() / 2, prefix.back() / 2);
        assert(got == (it == prefix.end() - 1 ? std::nullopt :
                          std::optional<std::size_t>(it - prefix.begin())));
    }
    std::vector<I> large(140000);
    RangeAddValueOrder many(large);
    for (int i = 1; i <= 1000; ++i) many.add(i, large.size() - i, 1);
    assert(many.count_band(0, large.size(), 1000, high) == 138000);
    assert(many.first_in_band(0, large.size(), 999, 999) == 999);
}
