// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardedOrderArrangements.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardedOrderArrangements.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>

namespace eez::daily::arrangement {
inline bool permute_even_sum_triples(std::vector<int> p, std::vector<int> q) {
    if (p.size() != q.size())
        return false;
    auto canon = [](std::vector<int> &a) {
        int n = detail::size(a.size());
        bool mobile = false;
        for (int i = 2; i < n; ++i) {
            int odds = (a[i] & 1) + (a[i - 1] & 1) + (a[i - 2] & 1);
            mobile |= odds == 2;
        }
        if (mobile) {
            std::vector<int> odd, even;
            for (int x : a)
                ((x & 1) ? odd : even).push_back(x);
            std::sort(odd.begin(), odd.end());
            if (even.size() >= 3)
                std::sort(even.begin(), even.end());
            a = std::move(odd);
            a.insert(a.end(), even.begin(), even.end());
        } else {
            for (int i = 0; i < n;) {
                if (a[i] & 1) {
                    ++i;
                    continue;
                }
                int j = i + 1;
                while (j < n && !(a[j] & 1))
                    ++j;
                if (j - i >= 3)
                    std::sort(a.begin() + i, a.begin() + j);
                i = j;
            }
        }
        return mobile;
    };
    bool x = canon(p), y = canon(q);
    return x == y && p == q;
}
inline bool swap_equal_ends(const std::vector<int> &p, const std::vector<int> &q) {
    if (p.size() != q.size())
        return false;
    int n = detail::size(p.size());
    if (n % 2 && p[n / 2] != q[n / 2])
        return false;
    auto pairs = [&](const auto &a) {
        std::vector<Swap> v;
        for (int i = 0; i < n / 2; ++i)
            v.emplace_back(std::minmax(a[i], a[n - 1 - i]));
        std::sort(v.begin(), v.end());
        return v;
    };
    return pairs(p) == pairs(q);
}
inline bool swap_when_gcd_is_minimum(std::vector<int> p, std::vector<int> q) {
    auto check = [](const auto &a) {
        for (int x : a)
            if (x <= 0)
                throw std::invalid_argument("values must be positive");
    };
    check(p);
    check(q);
    if (p.size() != q.size())
        return false;
    if (p.empty())
        return true;
    int m = *std::min_element(p.begin(), p.end());
    for (std::size_t i = 0; i < p.size(); ++i)
        if (p[i] % m && p[i] != q[i])
            return false;
    std::sort(p.begin(), p.end());
    std::sort(q.begin(), q.end());
    return p == q;
}
inline std::vector<Swap> sort_with_prime_lengths(std::vector<int> p) {
    detail::permutation(p);
    int n = static_cast<int>(p.size());
    std::vector<char> isp(n + 1, true);
    std::vector<int> before(n + 1), at(n);
    std::vector<Swap> ans;
    for (int i = 2; i <= n / i; ++i)
        if (isp[i])
            for (int j = i * i; j <= n; j += i)
                isp[j] = false;
    for (int i = 2; i <= n; ++i)
        before[i] = isp[i] ? i : before[i - 1];
    for (int i = 0; i < n; ++i)
        at[p[i]] = i;
    for (int i = 0; i < n; ++i)
        while (at[i] > i) {
            int j = at[i], k = j - before[j - i + 1] + 1;
            std::swap(at[p[k]], at[p[j]]);
            std::swap(p[k], p[j]);
            ans.emplace_back(k, j);
        }
    return ans;
}
inline std::optional<std::vector<int>> flip_into_two_permutations(const std::vector<int> &a,
                                                                  const std::vector<int> &b) {
    if (a.size() != b.size())
        return {};
    int n = detail::size(a.size());
    std::map<int, std::vector<Swap>> occ;
    for (int i = 0; i < n; ++i) {
        occ[a[i]].emplace_back(i, 0);
        occ[b[i]].emplace_back(i, 1);
    }
    std::vector<std::vector<Swap>> edges(n);
    for (const auto &[v, o] : occ) {
        (void)v;
        if (o.size() != 2)
            return {};
        auto [x, h] = o[0];
        auto [y, k] = o[1];
        int need = h ^ k ^ 1;
        edges[x].emplace_back(y, need);
        edges[y].emplace_back(x, need);
    }
    std::vector<int> bit(n, -1), ans;
    for (int i = 0; i < n; ++i)
        if (bit[i] < 0) {
            std::vector<int> group[2], todo{i};
            bit[i] = 0;
            while (!todo.empty()) {
                int u = todo.back();
                todo.pop_back();
                group[bit[u]].push_back(u);
                for (auto [v, t] : edges[u]) {
                    if (bit[v] < 0) {
                        bit[v] = bit[u] ^ t;
                        todo.push_back(v);
                    } else if (bit[v] != (bit[u] ^ t))
                        return {};
                }
            }
            auto &take = group[group[1].size() <= group[0].size() ? 1 : 0];
            ans.insert(ans.end(), take.begin(), take.end());
        }
    return ans;
}
namespace detail {
struct OrderVacancies {
    int z = 1, n;
    std::vector<int> count;
    explicit OrderVacancies(int n_) : n(n_) {
        while (z < n)
            z *= 2;
        count.assign(2 * z, 0);
        for (int i = 0; i < n; ++i)
            count[z + i] = 1;
        for (int i = z - 1; i > 0; --i)
            count[i] = count[i * 2] + count[i * 2 + 1];
    }
    int kth(int k) const {
        int u = 1;
        while (u < z) {
            u *= 2;
            if (k >= count[u]) {
                k -= count[u];
                ++u;
            }
        }
        return u - z;
    }
    int rank(int i) const {
        int s = 0;
        for (int u = z + i; u > 1; u /= 2)
            if (u % 2)
                s += count[u - 1];
        return s;
    }
    void erase(int i) {
        for (int u = z + i; u; u /= 2)
            --count[u];
    }
};
} // namespace detail
struct InversionSwapChoice {
    std::int64_t change;
    std::uint64_t choices;
    Swap example;
};
inline std::optional<InversionSwapChoice> best_inversion_swap(const std::vector<int> &a) {
    int n = detail::size(a.size());
    if (n < 2)
        return {};
    std::vector<int> key = a;
    std::sort(key.begin(), key.end());
    key.erase(std::unique(key.begin(), key.end()), key.end());
    std::vector<int> rank(n);
    for (int i = 0; i < n; ++i)
        rank[i] = int(std::lower_bound(key.begin(), key.end(), a[i]) - key.begin());
    InversionSwapChoice best{std::numeric_limits<std::int64_t>::max(), 0, {-1, -1}};
    for (int i = 0; i + 1 < n; ++i) {
        std::vector<int> bit(key.size() + 1);
        auto prefix = [&](int x) {
            int sum = 0;
            for (; x; x -= x & -x)
                sum += bit[x];
            return sum;
        };
        for (int j = i + 1; j < n; ++j) {
            int u = std::min(rank[i], rank[j]), v = std::max(rank[i], rank[j]);
            std::int64_t d = 0;
            if (u != v) {
                d = 1LL + prefix(v) - prefix(u + 1) + prefix(v + 1) - prefix(u);
                if (rank[i] > rank[j])
                    d = -d;
            }
            if (d < best.change)
                best = {d, 1, {i, j}};
            else if (d == best.change)
                ++best.choices;
            for (int t = rank[j] + 1; t < (int)bit.size(); t += t & -t)
                ++bit[t];
        }
    }
    return best;
}
inline std::optional<std::uint64_t> position_cost_avoid_equal(const std::vector<int> &a,
                                                              const std::vector<int> &b) {
    if (a.size() != b.size())
        return {};
    int n = detail::size(a.size()), m = 0, f = 0, maj = 0;
    std::uint64_t cost = 0;
    std::map<int, int> count;
    for (int i = 0; i < n; ++i)
        if (a[i] == b[i]) {
            cost += i;
            ++m;
            int c = ++count[a[i]];
            if (c > f) {
                f = c;
                maj = a[i];
            }
        }
    int excess = 2 * f - m;
    for (int i = 0; i < n && excess > 0; ++i)
        if (a[i] != b[i] && a[i] != maj && b[i] != maj) {
            cost += i;
            --excess;
        }
    if (excess > 0)
        return {};
    return cost;
}
inline std::optional<Swap> nearest_by_one_swap(const std::vector<int> &a, bool smaller = true) {
    int n = detail::size(a.size());
    auto less = [&](int x, int y) { return smaller ? x < y : x > y; };
    for (int i = n - 2; i >= 0; --i)
        if (less(a[i + 1], a[i])) {
            int j = n - 1;
            while (!less(a[j], a[i]))
                --j;
            while (j > i + 1 && a[j - 1] == a[j])
                --j;
            return Swap{i, j};
        }
    return {};
}
inline std::vector<int> reconstruct_indexed_insertions(const std::vector<int> &value,
                                                       const std::vector<int> &at) {
    if (value.size() != at.size())
        throw std::invalid_argument("insertion lengths");
    int n = detail::size(at.size());
    detail::OrderVacancies f(n);
    std::vector<int> out(n);
    for (int t = n - 1; t >= 0; --t) {
        if (at[t] < 0 || at[t] > t)
            throw std::invalid_argument("insertion position");
        int j = f.kth(at[t]);
        out[j] = value[t];
        f.erase(j);
    }
    return out;
}
inline std::optional<std::vector<int>> queue_from_taller_counts(const std::vector<int> &height,
                                                                const std::vector<int> &before) {
    if (height.size() != before.size())
        return {};
    int n = detail::size(height.size());
    std::vector<int> ids(n), out(n);
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        if (height[i] != height[j])
            return height[i] < height[j];
        if (before[i] != before[j])
            return before[i] > before[j];
        return i < j;
    });
    detail::OrderVacancies f(n);
    for (int t = 0; t < n; ++t) {
        int i = ids[t], k = before[i];
        if (k < 0 || k >= n - t || (t && height[i] == height[ids[t - 1]] && k == before[ids[t - 1]]))
            return {};
        int j = f.kth(k);
        out[j] = i;
        f.erase(j);
    }
    return out;
}
} // namespace eez::daily::arrangement
