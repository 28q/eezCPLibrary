// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderingRepairPlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderingRepairPlans.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
namespace eez::daily::arrangement {
// Unlocked entries may be replaced by arbitrary mathematical integers.
inline std::optional<int> strict_replacements_with_anchors(const std::vector<int> &a,
                                                           const std::vector<bool> &fixed) {
    if (a.size() != fixed.size())
        throw std::invalid_argument("fixed flags");
    int n = detail::size(a.size());
    std::int64_t low = std::numeric_limits<std::int64_t>::min();
    int begin = 0, edits = 0;
    for (int i = 0; i <= n; ++i)
        if (i == n || fixed[i]) {
            auto high = i == n ? std::numeric_limits<std::int64_t>::max() : std::int64_t(a[i]) - i;
            if (high < low)
                return {};
            std::vector<std::int64_t> tails;
            for (int j = begin; j < i; ++j) {
                auto x = std::int64_t(a[j]) - j;
                if (x < low || x > high)
                    continue;
                auto it = std::upper_bound(tails.begin(), tails.end(), x);
                if (it == tails.end())
                    tails.push_back(x);
                else
                    *it = x;
            }
            edits += (i - begin) - static_cast<int>(tails.size());
            begin = i + 1;
            low = high;
        }
    return edits;
}
struct ReversedDot {
    std::int64_t value;
    Interval interval;
};
inline ReversedDot maximize_dot_after_reversal(const std::vector<int> &a, const std::vector<int> &b) {
    int n = detail::size(a.size());
    if (a.size() != b.size())
        throw std::invalid_argument("lengths");
    if (n > 6000)
        throw std::length_error("quadratic cap");
    std::int64_t base = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] < -1000000 || a[i] > 1000000 || b[i] < -1000000 || b[i] > 1000000)
            throw std::invalid_argument("absolute value cap");
        base += std::int64_t(a[i]) * b[i];
    }
    ReversedDot ans{base, {0, 0}};
    auto grow = [&](int l, int r) {
        auto v = base;
        for (; l >= 0 && r < n; --l, ++r) {
            v += (std::int64_t(a[r]) - a[l]) * (std::int64_t(b[l]) - b[r]);
            if (v > ans.value)
                ans = {v, {l, r + 1}};
        }
    };
    for (int i = 0; i < n; ++i) {
        grow(i - 1, i + 1);
        grow(i, i + 1);
    }
    return ans;
}
inline std::optional<std::vector<int>> one_sided_permutation_slots(const std::vector<int> &a,
                                                                   const std::vector<bool> &may_decrease) {
    if (a.size() != may_decrease.size())
        throw std::invalid_argument("direction flags");
    int n = detail::size(a.size());
    std::vector<int> p(n), down, up;
    for (int i = 0; i < n; ++i)
        (may_decrease[i] ? down : up).push_back(i);
    auto order = [&](int i, int j) { return a[i] != a[j] ? a[i] < a[j] : i < j; };
    std::sort(down.begin(), down.end(), order);
    std::sort(up.begin(), up.end(), order);
    int t = 0;
    for (int i : down) {
        p[i] = ++t;
        if (p[i] > a[i])
            return {};
    }
    for (int i : up) {
        p[i] = ++t;
        if (p[i] < a[i])
            return {};
    }
    return p;
}
inline std::vector<Interval> shortest_erasures_for_sorted_remainder(const std::vector<int> &a) {
    int n = detail::size(a.size()), s = n;
    while (s > 0 && (s == n || a[s - 1] <= a[s]))
        --s;
    if (!s)
        return {{0, 0}};
    int r = s, best = n;
    std::vector<Interval> ans;
    for (int l = 0; l <= n && (l < 2 || a[l - 2] <= a[l - 1]); ++l) {
        r = std::max(r, l);
        while (r < n && l > 0 && a[l - 1] > a[r])
            ++r;
        if (r - l < best) {
            best = r - l;
            ans.clear();
        }
        if (r - l == best)
            ans.emplace_back(l, r);
    }
    return ans;
}
struct GiftDerangement {
    int satisfied;
    std::vector<int> recipient;
};
inline std::optional<GiftDerangement> maximize_receiving_preferences(const std::vector<int> &wish) {
    int n = detail::size(wish.size());
    std::vector<int> p(n, -1), owner(n, -1), giver, missing;
    for (int i = 0; i < n; ++i) {
        int j = wish[i];
        if (j < 0 || j >= n)
            throw std::invalid_argument("recipient label");
        if (i != j && owner[j] < 0) {
            p[i] = j;
            owner[j] = i;
        }
    }
    if (n == 1)
        return {};
    for (int i = 0; i < n; ++i) {
        if (p[i] < 0)
            giver.push_back(i);
        if (owner[i] < 0)
            missing.push_back(i);
    }
    int k = static_cast<int>(giver.size());
    if (k == 1 && giver[0] == missing[0]) {
        int u = giver[0];
        int j = wish[u] != u ? owner[wish[u]] : (u ? 0 : 1);
        p[u] = p[j];
        p[j] = u;
    } else if (k) {
        std::vector<int> pos(n, -1);
        std::vector<bool> banned(k);
        for (int i = 0; i < k; ++i)
            pos[missing[i]] = i;
        for (int i = 0; i < k; ++i)
            if (pos[giver[i]] >= 0)
                banned[(pos[giver[i]] - i + k) % k] = true;
        int shift = 0;
        while (shift < k && banned[shift])
            ++shift;
        if (shift == k)
            throw std::logic_error("derangement shift");
        for (int i = 0; i < k; ++i)
            p[giver[i]] = missing[(i + shift) % k];
    }
    int satisfied = 0;
    for (int i = 0; i < n; ++i)
        satisfied += p[i] == wish[i];
    return GiftDerangement{satisfied, std::move(p)};
}
// Count permutations of [0,N) in which exactly K values x are followed immediately by x+1.
inline std::uint32_t count_exact_preserved_adjacencies(int n, int k) {
    if (n < 0 || n > 100000000 || k < 0)
        throw std::invalid_argument("n/k");
    if (!n)
        return k == 0;
    if (k >= n)
        return 0;
    constexpr std::uint64_t M = 1000000007;
    std::vector<std::uint64_t> f(n + 1, 1), g(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % M;
    auto base = f[n];
    for (auto t = M - 2; t; t /= 2) {
        if (t % 2)
            g[n] = g[n] * base % M;
        base = base * base % M;
    }
    for (int i = n; i > 0; --i)
        g[i - 1] = g[i] * i % M;
    auto choose = [&](int a, int b) { return f[a] * g[b] % M * g[a - b] % M; };
    std::uint64_t ans = 0;
    for (int j = k; j < n; ++j) {
        auto s = choose(j, k) * choose(n - 1, j) % M * f[n - j] % M;
        ans = (ans + ((j - k) % 2 ? M - s : s)) % M;
    }
    return static_cast<std::uint32_t>(ans);
}
inline std::vector<std::int64_t> starting_credit_for_all_rotations(const std::vector<int> &delta) {
    int n = detail::size(delta.size());
    std::vector<std::int64_t> p(2 * n + 1), ans(n);
    if (!n)
        return ans;
    for (int i = 0; i < 2 * n; ++i)
        p[i + 1] = p[i] + delta[i % n];
    std::deque<int> q;
    for (int i = 1; i < 2 * n; ++i) {
        while (!q.empty() && p[q.back()] >= p[i])
            q.pop_back();
        q.push_back(i);
        int l = i - n;
        if (l >= 0) {
            while (q.front() <= l)
                q.pop_front();
            ans[l] = std::max<std::int64_t>(0, p[l] - p[q.front()]);
        }
    }
    return ans;
}
inline std::uint64_t count_preimages_of_best_reversal(const std::vector<int> &p) {
    detail::permutation(p);
    int n = static_cast<int>(p.size());
    if (!n)
        return 1;
    std::uint64_t ways = 0;
    for (int i = 0; i < n && p[i] == i; ++i)
        ways += std::max(1, n - i - 1);
    return ways;
}
struct PointwiseMaxDecomposition {
    std::vector<int> first, second;
};
inline std::optional<PointwiseMaxDecomposition>
decompose_into_pointwise_max_permutations(const std::vector<int> &a) {
    int n = detail::size(a.size());
    std::vector<int> p(n, -1), q(n, -1), cnt(n);
    std::set<int> freep, freeq;
    for (int i = 0; i < n; ++i) {
        freep.insert(i);
        freeq.insert(i);
    }
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (x < 0 || x >= n || cnt[x] == 2)
            return {};
        if (cnt[x]++ == 0) {
            p[i] = x;
            freep.erase(x);
        } else {
            q[i] = x;
            freeq.erase(x);
        }
    }
    auto fill = [&](std::vector<int> &v, std::set<int> &unused) {
        std::vector<Swap> slots;
        for (int i = 0; i < n; ++i)
            if (v[i] < 0)
                slots.emplace_back(a[i], i);
        std::sort(slots.begin(), slots.end());
        for (auto [x, i] : slots) {
            auto it = unused.upper_bound(x);
            if (it == unused.begin())
                return false;
            --it;
            v[i] = *it;
            unused.erase(it);
        }
        return true;
    };
    if (!fill(p, freep) || !fill(q, freeq))
        return {};
    return PointwiseMaxDecomposition{std::move(p), std::move(q)};
}
} // namespace eez::daily::arrangement
