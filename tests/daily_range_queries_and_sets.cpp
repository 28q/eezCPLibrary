#include "../daily/data-structure/IntervalSet.hpp"
#include "../daily/data-structure/KSmallestSum.hpp"
#include "../daily/data-structure/MexSet.hpp"
#include "../daily/data-structure/OfflineDistinctCount.hpp"
#include "../daily/data-structure/WaveletMatrix.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <functional>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace eez::daily;

static void check_sets(std::mt19937& rng) {
    for (unsigned round = 0; round < 60; ++round) {
        IntervalSet<int> segments;
        MexSet mex;
        KSmallestSum<int, long long> low;
        std::vector<bool> points(51);
        std::multiset<int> values;
        std::size_t k = 0;
        for (int t = 0; t < 900; ++t) {
            int l = int(rng() % 52) - 25, r = int(rng() % 52) - 25;
            if (l > r) std::swap(l, r);
            const bool add = rng() % 2;
            if (add) segments.add(l, r); else segments.erase(l, r);
            std::fill(points.begin() + (l + 25), points.begin() + (r + 25), add);
            std::map<int, int> expected;
            for (int i = -25; i < 26;) {
                if (!points[i + 25]) { ++i; continue; }
                const auto a = i;
                while (i < 26 && points[i + 25]) ++i;
                expected.emplace(a, i);
            }
            assert(segments.intervals() == expected);
            assert(segments.covers(l, r) == std::all_of(points.begin() + (l + 25), points.begin() + (r + 25),
                                                       [](bool x) { return x; }));
            const int x = int(rng() % 48) - 8;
            for (int p = -25; p <= 26; ++p) {
                std::optional<std::pair<int, int>> want;
                for (const auto& [a, b] : expected) if (a <= p && p < b) want = std::pair{a, b};
                assert(segments.component(p) == want);
                assert(segments.contains(p) == want.has_value());
            }
            switch (rng() % 5) {
            case 0: case 1:
                values.insert(x);
                mex.insert(x);
                low.insert(x);
                break;
            case 2: case 3: {
                const auto pos = values.find(x);
                const bool present = pos != values.end();
                assert(mex.erase_one(x) == present && low.erase_one(x) == present);
                if (present) values.erase(pos);
                break;
            }
            case 4:
                k = rng() % 140;
                low.set_k(k);
                break;
            }
            long long sum = 0;
            std::size_t rem = k;
            for (int v : values) {
                if (!rem) break;
                --rem;
                sum += v;
            }
            int m = 0;
            while (values.contains(m)) ++m;
            assert(mex.mex() == m && mex.count(x) == values.count(x));
            assert(low.sum() == sum && low.size() == values.size() && low.k() == k);
        }
    }
    IntervalSet<long long> wide;
    wide.add(LLONG_MIN, LLONG_MAX);
    wide.erase(-2, 2);
    assert(wide.covers(LLONG_MIN, -2) && wide.covers(2, LLONG_MAX));
    assert(!wide.contains(LLONG_MAX) && !wide.contains(0));
    wide.add(-2, 2);
    assert(wide.intervals().size() == 1);
    MexSet mex;
    mex.insert(INT_MAX);
    mex.insert(INT_MIN);
    assert(mex.mex() == 0 && mex.count(INT_MAX) == 1 && mex.erase_one(INT_MIN));
    KSmallestSum<int, long long> low(5);
    low.insert(INT_MIN);
    low.insert(INT_MIN);
    assert(low.sum() == 2LL * INT_MIN);
    low.set_k(0);
    assert(low.sum() == 0);
}

static void check_queries(std::mt19937& rng) {
    for (unsigned t = 0; t < 1200; ++t) {
        const auto n = t % 113;
        std::vector<int> a(n);
        for (auto& x : a) x = int(rng() % (1 + t % 53)) - int(t % 31);
        if (n > 2 && t % 3 == 0) { a.front() = INT_MIN; a.back() = INT_MAX; }
        const WaveletMatrix wm(a);
        assert(wm.size() == n);
        std::vector<std::pair<std::size_t, std::size_t>> qs;
        std::vector<std::size_t> want_distinct;
        for (int j = 0; j < 95; ++j) {
            auto l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            qs.emplace_back(l, r);
            std::vector<int> sorted(a.begin() + l, a.begin() + r);
            std::sort(sorted.begin(), sorted.end());
            want_distinct.push_back(std::set<int>(sorted.begin(), sorted.end()).size());
            for (std::size_t k = 0; k < sorted.size(); ++k) assert(wm.kth(l, r, k) == sorted[k]);
            int x = int(rng() % 81) - 40, y = int(rng() % 81) - 40;
            if (x > y) std::swap(x, y);
            if (j % 4 == 0) x = INT_MIN;
            if (j % 4 == 1) y = INT_MAX;
            const auto lo = std::lower_bound(sorted.begin(), sorted.end(), x);
            const auto hi = std::lower_bound(sorted.begin(), sorted.end(), y);
            assert(wm.count(l, r, x) == std::size_t(std::count(sorted.begin(), sorted.end(), x)));
            assert(wm.count_less(l, r, x) == std::size_t(lo - sorted.begin()));
            assert(wm.count(l, r, x, y) == std::size_t(hi - lo));
            assert(wm.predecessor(l, r, x) == (lo == sorted.begin() ? std::nullopt : std::optional<int>(*std::prev(lo))));
            assert(wm.successor(l, r, x) == (lo == sorted.end() ? std::nullopt : std::optional<int>(*lo)));
        }
        assert(offline_distinct_count(a, qs) == want_distinct);
    }
    const std::vector<std::string> names{"a", "", "ab", "a"};
    const WaveletMatrix wm(names);
    assert(wm.kth(0, 4, 0).empty() && wm.count(0, 4, std::string("a")) == 2);
    const auto abs_less = [](int a, int b) { return std::abs(a) < std::abs(b); };
    assert(offline_distinct_count(std::vector{2, -2, 3}, {{0, 3}}, abs_less)[0] == 2);
}

int main() {
    std::mt19937 rng(550919);
    check_sets(rng);
    check_queries(rng);
}
