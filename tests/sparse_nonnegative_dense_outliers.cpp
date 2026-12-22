#include "fast/convolution/SparseNonnegativeConvolution.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <vector>

using namespace eez::fast;
namespace d = eez::fast::sparse_nonnegative_detail;
using U = std::uint64_t;
using W = __uint128_t;
using T = SparseNonnegativeTerm;
using V = std::vector<T>;
using S = SparseNonnegativeStatus;
using M = SparseNonnegativeMethod;
constexpr U hi = std::numeric_limits<U>::max();

static V from_map(const std::map<U, W>& coefficients) {
    V out;
    W sum = 0;
    for (const auto [e, c] : coefficients) {
        assert(c <= hi);
        if (c) out.push_back({e, static_cast<U>(c)});
        sum += c;
    }
    assert(sum <= hi);
    return out;
}
static V direct(const V& a, const V& b) {
    std::map<U, W> want;
    for (T x : a) for (T y : b) {
        assert(W(x.exponent) + y.exponent <= hi);
        want[x.exponent + y.exponent] += W(x.coefficient) * y.coefficient;
    }
    return from_map(want);
}
static void sort(V& a) {
    std::sort(a.begin(), a.end(), [](T a,T b) { return a.exponent < b.exponent; });
}
static void compare_windows(const V& a, U period) {
    auto actual = d::core_windows(a, period);
    std::map<U, std::vector<U>> residues;
    for (T t : a) residues[t.exponent % period].push_back(t.exponent);
    for (unsigned miss = 0; miss <= 8; ++miss) {
        U best = hi;
        for (const auto& [residue, exponents] : residues) {
            (void)residue;
            const std::size_t keep = a.size() - miss;
            if (exponents.size() < keep) continue;
            for (std::size_t i = 0; i + keep <= exponents.size(); ++i)
                best = std::min(best, exponents[i + keep - 1] - exponents[i]);
        }
        const auto w = actual[miss];
        assert((w.kept != 0) == (best != hi));
        if (w.kept) {
            assert(w.kept == a.size() - miss && w.hi - w.lo == best);
            const auto count = std::count_if(a.begin(), a.end(), [&](T t) {
                return w.lo <= t.exponent && t.exponent <= w.hi
                    && (t.exponent - w.lo) % period == 0;
            });
            assert(static_cast<std::size_t>(count) == w.kept);
        }
    }
}
int main() {
    std::mt19937_64 rng(0x33e53816a4829231ULL);
    std::size_t outputs = 0, windows = 0;
    for (unsigned t = 0; t < 320; ++t) {
        const U step = t % 2 ? 1 : 1'000'000'007ULL;
        const auto make = [&](unsigned side) {
            V x;
            const U start = (t % 4 == 0 ? (U(1) << 61) : U(0)) + 40 + 21 * side;
            const U gcd = t % 3 ? 1 + rng() % 1000 : 7'350'001;
            for (U i = 0; i < 17 + t % 7; ++i)
                x.push_back({start + (4 * i + (rng() % 3)) * step, gcd * (1 + rng() % 9)});
            const unsigned extras = 1 + (t + side) % 5;
            for (unsigned k = 0; k < extras; ++k) {
                // Exercise off-residue terms inside the core span and far
                // terms on both sides. Distinct i ensure no duplicate input.
                U exponent = (k % 3 == 0 && step != 1)
                    ? start + (2 * k + 2) * step + 3 + side
                    : k % 2 ? start - (10 + k) : start + 1'000'000 * step + k;
                x.push_back({exponent, 1 + rng() % 13});
            }
            sort(x);
            return x;
        };
        V a = make(0), b = make(1);
        if (t % 11 == 0) {
            const U left = (hi - (a.back().exponent + b.back().exponent)) / 2;
            const U right = hi - (a.back().exponent + b.back().exponent) - left;
            for (auto& x : a) x.exponent += left;
            for (auto& x : b) x.exponent += right;
        }
        compare_windows(a, step);
        compare_windows(b, step);
        const auto aw = d::core_windows(a, step), bw = d::core_windows(b, step);
        const auto x = aw[1 + t % 5], y = bw[1 + (t + 1) % 5];
        assert(x.kept && y.kept);
        const d::CorePlan plan{x, y, step, a.size() * b.size() - x.kept * y.kept, 0};
        const auto expected = direct(a, b);
        V got;
        assert(d::outlier_dense(a,b,plan,expected.size(),got) == S::exact && got == expected);
        got.clear();
        assert(d::outlier_dense(a,b,plan,expected.size()-1,got) == S::output_limit);
        outputs += expected.size();
        windows += 18;
    }

    for (unsigned t = 0; t < 12; ++t) {
        const U n = 25'001 + 5 * t;
        const U step = t % 2 ? 1 : 1'000'000'007ULL;
        const U ma = t % 3 ? 1 : 170'003, mb = t % 3 ? 1 : 160'001;
        V a,b;
        for (U i = 0; i < n; ++i) {
            a.push_back({5 + i * step, ma});
            b.push_back({33 + i * step, mb});
        }
        for (unsigned k = 0; k < 3; ++k) {
            a.push_back({(U(1) << 56) + rng() % (U(1) << 59),11 + k});
            b.push_back({(U(1) << 56) + rng() % (U(1) << 59),3 + k});
        }
        std::map<U, W> expected;
        for (U i = 0; i < 2 * n - 1; ++i)
            expected[38 + i * step] += W(ma) * mb * (i < n ? i + 1 : 2 * n - 1 - i);
        for (U i = n; i < a.size(); ++i) for (T u : b)
            expected[a[i].exponent + u.exponent] += W(a[i].coefficient) * u.coefficient;
        for (U i = n; i < b.size(); ++i) for (U j = 0; j < n; ++j)
            expected[b[i].exponent + a[j].exponent] += W(b[i].coefficient) * a[j].coefficient;
        const auto want = from_map(expected);
        sort(a);
        sort(b);
        SparseNonnegativeOptions o;
        o.max_dense_span = o.max_transform = 65'536;
        o.max_folds = 0;
        const auto selected = d::outlier_plan(a,b,o,o.max_dense_span);
        assert(selected.a.kept == n && selected.b.kept == n && selected.step == step);
        auto no_direct = o;
        no_direct.max_pair_products = 0;
        assert(!d::outlier_plan(a,b,no_direct,no_direct.max_dense_span).a.kept);
        std::shuffle(a.begin(),a.end(),rng);
        std::shuffle(b.begin(),b.end(),rng);
        const auto r = sparse_nonnegative_convolution(a,b,o);
        assert(r.status == S::exact && r.method == M::dense && r.folds == 0 && r.terms == want);
        auto capped = o;
        capped.max_output = want.size() - 1;
        const auto short_result = sparse_nonnegative_convolution(a,b,capped);
        assert(short_result.status == S::output_limit && short_result.terms.empty());
        auto forced = o;
        forced.method = M::folded;
        assert(sparse_nonnegative_convolution(a,b,forced).status == S::work_limit);
        outputs += want.size();
    }
    std::cout << "332 exact outlier cases, " << outputs << " coefficients, " << windows
              << " independent windows, uint64 endpoints and cap/forced controls\n";
}
