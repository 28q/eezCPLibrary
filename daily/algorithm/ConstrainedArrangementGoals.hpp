// https://28q.github.io/eezCPLibrary/daily/algorithm/ConstrainedArrangementGoals.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConstrainedArrangementGoals.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>

namespace eez::daily::arrangement {
struct AlternatingParityOrder {
    std::int64_t swaps;
    std::vector<int> indices;
};
inline std::optional<AlternatingParityOrder>
minimum_adjacent_swaps_to_alternate_parity(const std::vector<int> &a) {
    int n = detail::size(a.size());
    std::vector<int> ix[2];
    for (int i = 0; i < n; ++i)
        ix[a[i] & 1].push_back(i);
    std::optional<AlternatingParityOrder> best;
    for (int first = 0; first < 2; ++first) {
        if ((int)ix[first].size() != (n + 1) / 2)
            continue;
        int ptr[2]{};
        AlternatingParityOrder now{0, {}};
        for (int i = 0; i < n; ++i) {
            int type = first ^ (i & 1), j = ix[type][ptr[type]++];
            if (type)
                now.swaps += j < i ? i - j : j - i;
            now.indices.push_back(j);
        }
        if (!best || best->swaps > now.swaps)
            best = std::move(now);
    }
    return best;
}
// For this API alone, the returned permutation contains labels 1,...,N.
inline std::optional<std::vector<int>> permutation_with_interval_sum(int n, int l, int r, std::int64_t sum) {
    if (n < 0 || n > 100000000 || l < 0 || r < l || r > n)
        throw std::invalid_argument("interval");
    int k = r - l;
    std::int64_t low = std::int64_t(k) * (k + 1) / 2, high = std::int64_t(k) * (2LL * n - k + 1) / 2;
    if (sum < low || sum > high)
        return {};
    std::vector<int> p(n);
    std::vector<char> used(n + 1);
    sum -= low;
    for (int i = k - 1; i >= 0; --i) {
        int add = static_cast<int>(std::min<std::int64_t>(sum, n - k));
        sum -= add;
        p[l + i] = i + 1 + add;
        used[p[l + i]] = true;
    }
    int x = 1;
    for (int i = 0; i < n; ++i)
        if (i < l || i >= r) {
            while (used[x])
                ++x;
            p[i] = x++;
        }
    return p;
}
inline std::vector<std::int64_t> circular_assignment_rotation_costs(const std::vector<int> &target) {
    int n = detail::size(target.size());
    if (!n)
        return {};
    std::vector<std::int64_t> cnt(2 * n + 1), sum(2 * n + 1), out(n);
    for (int i = 0; i < n; ++i) {
        if (target[i] < 0 || target[i] >= n)
            throw std::invalid_argument("target");
        int x = (target[i] - i + n) % n;
        for (int j : {x, x + n}) {
            ++cnt[j + 1];
            sum[j + 1] += j;
        }
    }
    for (int i = 1; i <= 2 * n; ++i) {
        cnt[i] += cnt[i - 1];
        sum[i] += sum[i - 1];
    }
    for (int l = 0; l < n; ++l) {
        int m = l + n / 2 + 1, r = l + n;
        out[l] = (sum[m] - sum[l]) - l * (cnt[m] - cnt[l]) + r * (cnt[r] - cnt[m]) - (sum[r] - sum[m]);
    }
    return out;
}
struct PairScoreBlock {
    std::uint32_t left, right;
};
inline std::vector<int> order_blocks_by_cross_score(const std::vector<PairScoreBlock> &a) {
    int n = detail::size(a.size());
    std::vector<int> id(n);
    std::iota(id.begin(), id.end(), 0);
    std::sort(id.begin(), id.end(), [&](int i, int j) {
        bool iz = !a[i].left && !a[i].right, jz = !a[j].left && !a[j].right;
        if (iz != jz)
            return !iz;
        auto u = std::uint64_t(a[i].left) * a[j].right, v = std::uint64_t(a[j].left) * a[i].right;
        return u != v ? u > v : i < j;
    });
    return id;
}
inline std::optional<std::vector<int>> arrange_peak_valley_counts(int n, int peaks, int valleys) {
    if (n < 0 || n > 100000000 || peaks < 0 || valleys < 0)
        throw std::invalid_argument("size/count");
    if (std::int64_t(peaks) + valleys > std::max(0, n - 2) || peaks - valleys > 1 || valleys - peaks > 1)
        return {};
    std::vector<int> v(n);
    std::iota(v.begin(), v.end(), 0);
    int turns = peaks + valleys, start = 0;
    bool up = peaks >= valleys;
    for (int i = 0; i < n - 1; ++i) {
        if (up) {
            std::reverse(v.begin() + start, v.begin() + i + 1);
            start = i + 1;
        }
        if (i < turns)
            up = !up;
    }
    if (n)
        std::reverse(v.begin() + start, v.end());
    return v;
}
inline std::vector<Interval> lexicographically_largest_suffix_packets(const std::vector<int> &p) {
    detail::permutation(p);
    int n = static_cast<int>(p.size());
    std::vector<int> at(n);
    for (int i = 0; i < n; ++i)
        at[p[i]] = i;
    std::vector<Interval> ans;
    int hi = n;
    for (int v = n - 1; v >= 0; --v)
        if (at[v] < hi) {
            ans.emplace_back(at[v], hi);
            hi = at[v];
        }
    return ans;
}
inline std::vector<std::vector<int>> forced_odd_even_sort_rounds(std::vector<int> a, int first = 0) {
    if (first < 0 || first > 1)
        throw std::invalid_argument("initial parity");
    int n = detail::size(a.size());
    std::vector<std::vector<int>> rounds;
    for (int phase = first; !std::is_sorted(a.begin(), a.end()); phase ^= 1) {
        std::vector<int> moves;
        for (int i = phase; i + 1 < n; i += 2)
            if (a[i] > a[i + 1]) {
                std::swap(a[i], a[i + 1]);
                moves.push_back(i);
            }
        rounds.push_back(std::move(moves));
    }
    return rounds;
}
// nullopt = insert an unspecified value, integer = remove that minimum.
inline std::optional<std::vector<int>>
recover_priority_queue_insertions(const std::vector<std::optional<int>> &events) {
    std::vector<int> pending, picks;
    for (auto it = events.rbegin(); it != events.rend(); ++it) {
        if (*it)
            pending.push_back(**it);
        else {
            if (pending.empty())
                return {};
            picks.push_back(pending.back());
            pending.pop_back();
        }
    }
    if (!pending.empty())
        return {};
    std::reverse(picks.begin(), picks.end());
    std::priority_queue<int, std::vector<int>, std::greater<int>> q;
    std::size_t j = 0;
    for (auto e : events)
        if (!e)
            q.push(picks[j++]);
        else {
            if (q.empty() || q.top() != *e)
                return {};
            q.pop();
        }
    return picks;
}
inline std::uint32_t count_all_winning_assignments(std::vector<int> a, std::vector<int> b,
                                                   std::uint32_t mod = 1000000007) {
    if (!mod)
        throw std::invalid_argument("zero modulus");
    if (a.size() != b.size())
        return 0;
    int n = detail::size(a.size());
    std::sort(a.begin(), a.end());
    std::sort(b.rbegin(), b.rend());
    std::uint64_t out = 1 % mod;
    int start = n;
    for (int i = 0; i < n; ++i) {
        while (start > 0 && a[start - 1] > b[i])
            --start;
        int choices = n - start - i;
        if (choices <= 0)
            return 0;
        out = out * choices % mod;
    }
    return static_cast<std::uint32_t>(out);
}
inline std::vector<int> nonaveraging_permutation(int n) {
    if (n < 0 || n > 100000000)
        throw std::invalid_argument("size");
    std::vector<int> out;
    auto gen = [&](auto &&self, int m, int first, int step) -> void {
        if (!m)
            return;
        if (m == 1) {
            out.push_back(first);
            return;
        }
        self(self, (m + 1) / 2, first, step * 2);
        self(self, m / 2, first + step, step * 2);
    };
    out.reserve(n);
    gen(gen, n, 0, 1);
    return out;
}
} // namespace eez::daily::arrangement
