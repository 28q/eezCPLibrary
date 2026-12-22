#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/MultiMinPlus.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/MultiMinPlus.hpp.html
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

inline constexpr long long multi_min_plus_inf = std::numeric_limits<long long>::max();
enum class MultiMinPlusMode { Auto, Naive, Deterministic, Randomized };

namespace multi_min_plus_detail {
using Cost = long long;
using Vec = std::vector<Cost>;
using Wide = __int128_t;
using Tag = __uint128_t;
using Mode = MultiMinPlusMode;
constexpr Cost inf = multi_min_plus_inf;

struct Node {
    Vec a;
    std::vector<Tag> tie;
    int width;
};

// An arbitrary sequence times a convex sequence supported on 0,d,2d,...
// Within each residue the leftmost minimizing source is nondecreasing.
inline Vec add_convex(const Vec& a, const Vec& kernel, int d) {
    const int n = int(a.size()), m = int(kernel.size());
    Vec out(n + d * (m - 1), inf);
    std::vector<int> cols;
    for (int r = 0; r < std::min(n, d); ++r) {
        cols.clear();
        for (int i = 0; i <= (n - 1 - r) / d; ++i)
            if (a[r + i * d] != inf) cols.push_back(i);
        if (cols.empty()) continue;
        if (cols.size() == 1) {
            int x = r + cols[0]*d;
            for (int j = 0; j < m; ++j) out[x+j*d] = a[x] + kernel[j];
            continue;
        }
        auto solve = [&](auto&& self, int lo, int hi, int l, int h) -> void {
            if (lo >= hi || l >= h) return;
            int t = lo + (hi - lo) / 2;
            int p = l;
            while (p < h && cols[p] <= t - m) ++p;
            int best = p;
            Cost val = inf;
            for (; p < h && cols[p] <= t; ++p) {
                int x = cols[p];
                Cost v = a[r + x * d] + kernel[t - x];
                if (v < val) val = v, best = p;
            }
            out[r + t * d] = val;
            // Empty row: split at the gap, without inventing an argmin.
            self(self, lo, t, l, best + int(val != inf));
            self(self, t + 1, hi, best, h);
        };
        solve(solve, cols.front(), cols.back() + m, 0, int(cols.size()));
    }
    return out;
}

// Return the stride only when the finite support is a complete progression
// AND its successive marginal costs are nondecreasing.
inline int convex_stride(const Vec& a) {
    int prev = 0, d = 0;
    Wide last = 0;
    for (int j = 1; j < int(a.size()); ++j) if (a[j] != inf) {
        Wide delta = Wide(a[j]) - a[prev];
        if (d && (j - prev != d || delta < last)) return 0;
        d = j - prev;
        prev = j;
        last = delta;
    }
    return d;
}

struct Group {
    Cost base = 0;
    std::vector<Wide> slopes;
    void insert(const Vec& a, int d) {
        base += a[0];
        for (int j = d; j < int(a.size()); j += d)
            slopes.push_back(Wide(a[j]) - a[j - d]);
    }
    Vec kernel() {
        std::sort(slopes.begin(), slopes.end());
        Vec k(slopes.size() + 1);
        k[0] = base;
        for (int j = 0; j < int(slopes.size()); ++j)
            k[j + 1] = Cost(Wide(k[j]) + slopes[j]);
        return k;
    }
};

constexpr int block = 32;
// Minimum of every full block, including unaligned starts in the reversed RHS.
inline Vec sliding_min(const Vec& a) {
    int n = int(a.size());
    Vec f(n), out(n - block + 1);
    for (int i = 0; i < n; ++i)
        f[i] = i % block ? std::min(f[i-1], a[i]) : a[i];
    Cost suf = inf;
    for (int i = n - 1; i >= 0; --i) {
        if (i % block == block - 1) suf = inf;
        suf = std::min(suf, a[i]);
        if (i <= n - block) out[i] = std::min(suf, f[i + block - 1]);
    }
    return out;
}

template<bool Random>
Node merge(Node a, Node b, int radius) {
    // Use the sparser operand for indexed traversal.
    auto count = [](const Vec& v) { return int(v.size() - std::count(v.begin(), v.end(), inf)); };
    int na = count(a.a), nb = count(b.a);
    if (na > nb) std::swap(a, b), std::swap(na, nb);
    int n = int(a.a.size()), m = int(b.a.size()), len = n + m - 1;
    Node c{Vec(len, inf), {}, std::max(a.width, b.width)};
    if constexpr (Random) c.tie.resize(len);
    auto relax = [&](int k, int i, int j, Cost value, Cost& best, int& pos) {
        if constexpr (Random) {
            if (value > best) return;
            Tag tag = a.tie[i] + b.tie[j];
            if (value == best && tag >= c.tie[k]) return;
            c.tie[k] = tag;
        } else if (value >= best) return;
        best = value;
        pos = i;
    };

    // No window needed: use a cache-friendly outer product for small nodes,
    // or a Cartesian product of the actual finite supports.
    if (radius >= n - 1 && (n < 192 || m < 192 ||
                             4LL * na * nb <= 1LL * n * m)) {
        std::vector<int> js;
        if (nb != m) for (int j = 0; j < m; ++j) if (b.a[j] != inf) js.push_back(j);
        for (int i = 0; i < n; ++i) if (a.a[i] != inf) {
            int dummy = 0;
            if (js.empty()) {
                for (int j = 0; j < m; ++j)
                    relax(i+j, i, j, a.a[i]+b.a[j], c.a[i+j], dummy);
            } else {
                for (int j : js) relax(i+j, i, j, a.a[i]+b.a[j], c.a[i+j], dummy);
            }
        }
        return c;
    }
    const bool dense = na == n && nb == m;
    std::vector<int> ids;
    if (2LL * na < n) for (int i = 0; i < n; ++i) if (a.a[i] != inf) ids.push_back(i);
    std::reverse(b.a.begin(), b.a.end());
    const bool prune = ids.empty() && std::min({n, m, radius}) >= 96;
    Vec left_min, right_min;
    if (prune) {
        for (int i = 0; i <= n - block; i += block)
            left_min.push_back(*std::min_element(a.a.begin()+i, a.a.begin()+i+block));
        right_min = sliding_min(b.a);
    }
    int prev = 0;
    for (int k = 0; k < len; ++k) {
        int off = m - 1 - k;
        int lo = std::max({0, -off, prev - radius});
        int hi = std::min({n-1, k, prev + std::min(radius, n-1-prev)});
        if (lo > hi) continue;
        int pos = prev;
        Cost best = inf;
        auto visit = [&](int i) {
            Cost x = a.a[i], y = b.a[off+i];
            if (dense || (x != inf && y != inf))
                relax(k, i, k-i, x+y, best, pos);
        };
        if (!ids.empty()) {
            auto it = std::lower_bound(ids.begin(), ids.end(), lo);
            for (; it != ids.end() && *it <= hi; ++it) visit(*it);
        } else {
            int i = lo;
            if (prune && hi-lo >= 2*block) {
                // These guesses only seed an upper bound. Never discard a
                // possible improvement based on distance to a guess alone.
                int seed = std::clamp(prev, lo, hi);
                visit(seed);
                if (seed < hi) visit(seed+1);
                while (i % block) visit(i++);
                for (; i <= hi - block + 1; i += block) {
                    Cost x = left_min[i/block], y = right_min[off+i];
                    if (x == inf || y == inf) continue;
                    if (Random ? x+y > best : x+y >= best) continue;
                    for (int j = i; j < i + block; ++j) visit(j);
                }
            }
            for (; i <= hi; ++i) visit(i);
        }
        c.a[k] = best;
        if (best != inf) prev = pos; // Keep the last reachable split over holes.
    }
    return c;
}

template<bool Random>
Node product(std::vector<Node>& nodes, int l, int r, double log_budget) {
    if (r-l == 1) return std::move(nodes[l]);
    int mid = l+(r-l)/2;
    Node a = product<Random>(nodes, l, mid, log_budget);
    Node b = product<Random>(nodes, mid, r, log_budget);
    int w = std::max(a.width, b.width);
    // Zhou, Lemma 4.3: <=2w changes, each in [-w,w], total in [1,w].
    // If >w are positive then at most w-1 are negative, so the positive
    // mass is still <= (w-1)w+w. Either child's shift is bounded by w^2.
    int radius = int(std::min<long long>(1LL*w*w, std::max(a.a.size(), b.a.size())));
    if constexpr (Random) {
        // At most min(r-l,2w) nonzero adjustments in [-w,w]. Condition
        // on their count in each half, then sample the smaller count.
        double changes = std::min<long long>(r-l, 2LL*w);
        double u = w * (1.0 + std::sqrt(changes * log_budget));
        if (u < radius) radius = int(std::ceil(u));
    }
    return merge<Random>(std::move(a), std::move(b), radius);
}

inline Vec naive(const std::vector<Vec>& f) {
    Vec a{0};
    for (const auto& b : f) {
        Vec c(a.size()+b.size()-1, inf);
        for (int i = 0; i < int(a.size()); ++i) if (a[i] != inf)
            for (int j = 0; j < int(b.size()); ++j) if (b[j] != inf)
                c[i+j] = std::min(c[i+j], a[i]+b[j]);
        a.swap(c);
    }
    return a;
}
} // namespace multi_min_plus_detail

// All coefficients of the min-plus product. Auto is exact.
// Randomized is opt-in Monte Carlo; pass an independent seed for a new run.
inline std::vector<long long> multi_min_plus(
        const std::vector<std::vector<long long>>& f,
        MultiMinPlusMode mode = MultiMinPlusMode::Auto,
        std::uint64_t seed = 0x9e3779b97f4a7c15ULL) {
    using namespace multi_min_plus_detail;
    constexpr int limit = std::numeric_limits<int>::max() - 1;
    if (f.size() > std::size_t(limit)) throw std::length_error("too many factors");
    int len = 1, shift = 0, stride = 0;
    Wide bound = 0;
    bool zero = false;
    for (const auto& a : f) {
        if (a.empty()) return {};
        if (a.size()-1 > std::size_t(limit-len)) throw std::length_error("product too long");
        len += int(a.size())-1;
        int first = -1;
        Wide mx = 0;
        for (int i = 0; i < int(a.size()); ++i) if (a[i] != inf) {
            if (first == -1) first = i;
            if (stride != 1) stride = std::gcd(stride, i-first);
            mx = std::max(mx, std::max(Wide(a[i]), -Wide(a[i])));
        }
        if (first == -1) zero = true;
        else shift += first;
        bound += mx;
    }
    if (zero) return Vec(len, inf);
    if (bound >= inf) throw std::overflow_error("sum of per-factor absolute bounds too large");
    if (mode == Mode::Naive || (mode == Mode::Auto && len <= 640 && f.size() <= 64))
        return naive(f);
    stride = std::max(1, stride);
    Cost bias = 0;
    std::map<int, Group> groups;
    std::vector<Node> nodes;
    for (const auto& a : f) {
        int l = 0, r = int(a.size())-1;
        while (a[l] == inf) ++l;
        while (a[r] == inf) --r;
        if (l == r) { bias += a[l]; continue; }
        int w = (r-l)/stride;
        Vec v(w+1);
        for (int j = 0; j <= w; ++j) v[j] = a[l+j*stride];
        int d = mode == Mode::Deterministic ? 0 : convex_stride(v);
        if (d) groups[d].insert(v, d);
        else nodes.push_back({std::move(v), {}, w});
    }

    Vec ans{bias};
    if (!nodes.empty()) {
        int n = int(nodes.size());
        if (mode == Mode::Randomized) {
            std::mt19937_64 rng(seed);
            for (auto& a : nodes) {
                a.tie.resize(a.a.size());
                for (auto& x : a.tie) x = rng();
            }
            std::shuffle(nodes.begin(), nodes.end(), rng);
            double budget = std::log(4e10 * len * double(n));
            ans = product<true>(nodes, 0, n, budget).a;
        } else {
            ans = product<false>(nodes, 0, n, 0).a;
        }
        if (bias) for (auto& x : ans) if (x != inf) x += bias;
    }

    for (auto& item : groups) ans = add_convex(ans, item.second.kernel(), item.first);
    if (int(ans.size()) == len) return ans;
    Vec out(len, inf);
    for (int j = 0; j < int(ans.size()); ++j) out[shift+j*stride] = ans[j];
    return out;
}

} // namespace eez::fast
