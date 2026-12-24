// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructionPuzzles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructionPuzzles.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iterator>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
namespace eez::daily::arrangement {
inline std::uint32_t stack_sort_preimages(const std::vector<int> &q, std::uint32_t mod = 1000000007,
                                          int limit = 320) {
    detail::permutation(q);
    int n = static_cast<int>(q.size());
    if (!mod)
        throw std::invalid_argument("mod");
    if (n > limit)
        throw std::length_error("stack preimages");
    std::vector<std::vector<std::uint32_t>> d(n + 1, std::vector<std::uint32_t>(n + 1));
    for (int i = 0; i <= n; ++i)
        d[i][i] = 1 % mod;
    for (int l = n - 1; l >= 0; --l) {
        int hi = -1;
        for (int r = l + 1; r <= n; ++r) {
            hi = std::max(hi, q[r - 1]);
            if (q[r - 1] != hi)
                continue;
            std::uint64_t sum = 0;
            for (int m = l; m < r; ++m)
                sum = (sum + std::uint64_t(d[l][m]) * d[m][r - 1]) % mod;
            d[l][r] = static_cast<std::uint32_t>(sum);
        }
    }
    return d[0][n];
}
inline std::uint32_t same_bst_insertion_orders(const std::vector<int> &p) {
    detail::permutation(p);
    const int n = static_cast<int>(p.size());
    constexpr std::uint32_t mod = 1000000007;
    std::map<int, int> t;
    std::vector<int> parent(n, -1), sub(n, 1);
    std::uint64_t f = 1, prod = 1;
    for (int i = 0; i < n; ++i) {
        auto it = t.lower_bound(p[i]);
        if (it != t.end())
            parent[i] = it->second;
        if (it != t.begin())
            parent[i] = std::max(parent[i], std::prev(it)->second);
        t.emplace(p[i], i);
        f = f * (i + 1) % mod;
    }
    for (int i = n - 1; i >= 0; --i) {
        prod = prod * sub[i] % mod;
        if (parent[i] >= 0)
            sub[parent[i]] += sub[i];
    }
    for (int k = mod - 2; k; k /= 2) {
        if (k & 1)
            f = f * prod % mod;
        prod = prod * prod % mod;
    }
    return static_cast<std::uint32_t>(f);
}
// next[i] = N means none; -1 means unconstrained.
inline std::optional<std::vector<int>> realize_next_greater_positions(const std::vector<int> &next) {
    int n = detail::size(next.size());
    int z = 1;
    while (z < n)
        z *= 2;
    std::vector<std::vector<int>> g(2 * z);
    std::vector<int> deg(2 * z);
    auto edge = [&](int a, int b) {
        g[a].push_back(b);
        ++deg[b];
    };
    for (int i = 1; i < z; ++i) {
        edge(i, 2 * i);
        edge(i, 2 * i + 1);
    }
    for (int i = 0; i < n; ++i) {
        int j = next[i];
        if (j == -1)
            continue;
        if (j <= i || j > n)
            return {};
        if (j < n)
            edge(z + j, z + i);
        for (int l = z + i + 1, r = z + j; l < r; l /= 2, r /= 2) {
            if (l & 1)
                edge(z + i, l++);
            if (r & 1)
                edge(z + i, --r);
        }
    }
    std::queue<int> q;
    for (int i = 1; i < 2 * z; ++i)
        if (!deg[i])
            q.push(i);
    std::vector<int> p(n);
    int left = n;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u >= z && u < z + n)
            p[u - z] = --left;
        for (int v : g[u])
            if (!--deg[v])
                q.push(v);
    }
    if (left)
        return {};
    return p;
}
enum class DistancedStatus { found, impossible, limit };
struct DistancedSequence {
    DistancedStatus status;
    std::vector<int> values;
    std::uint64_t visits;
};
inline DistancedSequence greatest_distanced_sequence(int n, std::uint64_t budget = 10000000) {
    if (n < 1 || n > 20)
        throw std::invalid_argument("distanced sequence requires 1..20");
    std::vector<int> a(2 * n - 1);
    std::uint64_t visits = 0;
    auto dfs = [&](auto &&self, int i, unsigned used) -> DistancedStatus {
        while (i < (int)a.size() && a[i])
            ++i;
        if (i == (int)a.size())
            return DistancedStatus::found;
        if (visits >= budget)
            return DistancedStatus::limit;
        ++visits;
        for (int k = n; k >= 1; --k)
            if (!(used & (1U << k)) && (k == 1 || (i + k < (int)a.size() && !a[i + k]))) {
                a[i] = k;
                if (k > 1)
                    a[i + k] = k;
                auto r = self(self, i + 1, used | (1U << k));
                if (r == DistancedStatus::found)
                    return r;
                a[i] = 0;
                if (k > 1)
                    a[i + k] = 0;
                if (r == DistancedStatus::limit)
                    return r;
            }
        return DistancedStatus::impossible;
    };
    auto r = dfs(dfs, 0, 0);
    if (r != DistancedStatus::found)
        a.clear();
    return {r, std::move(a), visits};
}
inline std::uint64_t count_divisible_position_permutations(int n) {
    if (n < 0 || n > 20)
        throw std::invalid_argument("divisibility arrangement requires 0..20");
    unsigned end = 1U << n;
    std::vector<std::uint64_t> dp(end);
    dp[0] = 1;
    std::vector<unsigned> mask(n + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (!(i % j) || !(j % i))
                mask[i] |= 1U << (j - 1);
    for (unsigned set = 0; set + 1 < end; ++set)
        for (unsigned avail = mask[1 + std::popcount(set)] & ~set; avail; avail &= avail - 1)
            dp[set | (avail & -avail)] += dp[set];
    return dp.back();
}
inline std::optional<std::vector<int>> permutation_with_k_neighbor_distances(int n, int k) {
    if (n < 0 || n > 100000000 || k < 0)
        throw std::invalid_argument("n/k");
    if (n <= 1) {
        if (k)
            return {};
        return n ? std::vector<int>{0} : std::vector<int>{};
    }
    if (!k || k >= n)
        return {};
    std::vector<int> out;
    out.reserve(n);
    for (int x = 0; x < n - k - 1; ++x)
        out.push_back(x);
    int lo = n - k - 1, hi = n - 1;
    while (lo <= hi) {
        out.push_back(lo++);
        if (lo <= hi)
            out.push_back(hi--);
    }
    return out;
}
struct CompletedChordMatching {
    std::vector<Swap> added;
    std::int64_t crossings;
};
inline CompletedChordMatching maximize_completed_chord_crossings(int pairs, const std::vector<Swap> &fixed) {
    if (pairs < 0 || pairs > 50000000)
        throw std::invalid_argument("chord count");
    int n = 2 * pairs;
    std::vector<int> mate(n, -1);
    auto put = [&](int i, int j) {
        if (i < 0 || i >= n || j < 0 || j >= n || i == j || mate[i] >= 0 || mate[j] >= 0)
            throw std::invalid_argument("chord endpoint");
        mate[i] = j;
        mate[j] = i;
    };
    for (auto [i, j] : fixed)
        put(i, j);
    std::vector<int> free;
    for (int i = 0; i < n; ++i)
        if (mate[i] < 0)
            free.push_back(i);
    CompletedChordMatching res;
    res.crossings = 0;
    int m = static_cast<int>(free.size() / 2);
    for (int i = 0; i < m; ++i) {
        put(free[i], free[i + m]);
        res.added.emplace_back(free[i], free[i + m]);
    }
    std::vector<int> bit(n + 1);
    auto sum = [&](int x) {
        int s = 0;
        for (; x; x -= x & -x)
            s += bit[x];
        return s;
    };
    for (int j = 0; j < n; ++j) {
        int i = mate[j];
        if (i < j)
            res.crossings += sum(j) - sum(i + 1);
        for (int k = std::min(i, j) + 1; k <= n; k += k & -k)
            bit[k] += (i > j ? 1 : -1);
    }
    return res;
}
struct ConsensusOrder {
    std::vector<int> order;
    std::uint64_t cost;
};
inline ConsensusOrder minimum_total_adjacent_consensus(int n, const std::vector<std::vector<int>> &ballots) {
    if (n < 0 || n > 20 || ballots.size() > 100000000U)
        throw std::invalid_argument("consensus sizes");
    std::vector<std::vector<int>> before(n, std::vector<int>(n));
    for (const auto &b : ballots) {
        if ((int)b.size() != n)
            throw std::invalid_argument("ballot length");
        detail::permutation(b);
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < j; ++i)
                ++before[b[i]][b[j]];
    }
    unsigned end = 1U << n;
    std::vector<std::uint64_t> dp(end, ~std::uint64_t{0});
    std::vector<int> last(end, -1);
    dp[0] = 0;
    for (unsigned s = 1; s < end; ++s)
        for (unsigned a = s; a; a &= a - 1) {
            int x = std::countr_zero(a);
            unsigned rest = s ^ (1U << x);
            std::uint64_t cost = dp[rest];
            for (unsigned b = rest; b; b &= b - 1)
                cost += before[x][std::countr_zero(b)];
            if (cost < dp[s]) {
                dp[s] = cost;
                last[s] = x;
            }
        }
    std::vector<int> p;
    for (unsigned s = end - 1; s;) {
        int x = last[s];
        p.push_back(x);
        s ^= 1U << x;
    }
    std::reverse(p.begin(), p.end());
    return {std::move(p), dp.back()};
}
struct BottleneckPairs {
    std::int64_t maximum;
    std::vector<Swap> pairs;
};
inline std::optional<BottleneckPairs> minimize_worst_value_gap_in_pairs(const std::vector<int> &a, int k) {
    if (k < 0)
        throw std::invalid_argument("negative pairs");
    int n = detail::size(a.size());
    if (k > n / 2)
        return {};
    if (!k)
        return BottleneckPairs{0, {}};
    std::vector<int> id(n);
    std::iota(id.begin(), id.end(), 0);
    std::sort(id.begin(), id.end(), [&](int i, int j) { return a[i] != a[j] ? a[i] < a[j] : i < j; });
    auto run = [&](std::int64_t d, std::vector<Swap> *out) {
        int t = 0;
        for (int i = 0; i + 1 < n && t < k; ++i)
            if (std::int64_t(a[id[i + 1]]) - a[id[i]] <= d) {
                if (out)
                    out->emplace_back(id[i], id[i + 1]);
                ++i;
                ++t;
            }
        return t == k;
    };
    std::int64_t lo = -1, hi = std::int64_t(a[id.back()]) - a[id.front()];
    while (hi - lo > 1) {
        auto mid = (hi + lo) / 2;
        if (run(mid, nullptr))
            hi = mid;
        else
            lo = mid;
    }
    BottleneckPairs out{hi, {}};
    run(hi, &out.pairs);
    return out;
}
} // namespace eez::daily::arrangement
