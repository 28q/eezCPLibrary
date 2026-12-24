// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestOrderProfiles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestOrderProfiles.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>

namespace eez::daily::arrangement {
inline std::vector<int> apply_prefix_sort_schedule(std::vector<int> p,
                                                   const std::vector<std::pair<int, bool>> &ops) {
    int n = detail::size(p.size());
    std::vector<std::pair<int, bool>> stack;
    for (auto [r, asc] : ops) {
        if (r < 0 || r > n)
            throw std::invalid_argument("prefix length");
        if (r <= 1)
            continue;
        while (!stack.empty() && stack.back().first <= r)
            stack.pop_back();
        stack.emplace_back(r, asc);
    }
    if (stack.empty())
        return p;
    int len = stack.front().first;
    std::vector<int> a(p.begin(), p.begin() + len);
    std::sort(a.begin(), a.end());
    int lo = 0, hi = len;
    stack.emplace_back(0, true);
    for (std::size_t t = 0; t + 1 < stack.size(); ++t)
        for (int i = stack[t].first; i > stack[t + 1].first;) {
            p[--i] = stack[t].second ? a[--hi] : a[lo++];
        }
    return p;
}
class CollectingNumberRounds {
    std::vector<int> p, at;
    int count;
    int broken(int x) const { return x >= 0 && x + 1 < (int)at.size() && at[x] > at[x + 1]; }

  public:
    explicit CollectingNumberRounds(std::vector<int> a) : p(std::move(a)), at(p.size()), count(!p.empty()) {
        detail::permutation(p);
        for (int i = 0; i < (int)p.size(); ++i)
            at[p[i]] = i;
        for (int i = 0; i + 1 < (int)p.size(); ++i)
            count += broken(i);
    }
    int rounds() const { return count; }
    int swap_positions(int i, int j) {
        int n = static_cast<int>(p.size());
        if (i < 0 || j < 0 || i >= n || j >= n)
            throw std::out_of_range("position");
        std::array<int, 4> x{p[i] - 1, p[i], p[j] - 1, p[j]};
        std::sort(x.begin(), x.end());
        auto stop = std::unique(x.begin(), x.end());
        for (auto it = x.begin(); it != stop; ++it)
            count -= broken(*it);
        std::swap(at[p[i]], at[p[j]]);
        std::swap(p[i], p[j]);
        for (auto it = x.begin(); it != stop; ++it)
            count += broken(*it);
        return count;
    }
};
inline bool reverse_between_equal_endpoints(const std::vector<int> &a, const std::vector<int> &b) {
    if (a.size() != b.size())
        return false;
    if (a.empty())
        return true;
    if (a.front() != b.front())
        return false;
    auto signature = [](const auto &x) {
        std::vector<Swap> e;
        for (std::size_t i = 1; i < x.size(); ++i)
            e.emplace_back(std::minmax(x[i - 1], x[i]));
        std::sort(e.begin(), e.end());
        return e;
    };
    return signature(a) == signature(b);
}
inline std::vector<std::vector<int>> sort_by_reversing_packet_order(std::vector<int> p) {
    detail::permutation(p);
    int n = static_cast<int>(p.size());
    std::vector<std::vector<int>> ans;
    std::vector<int> at(n), work(n);
    for (;;) {
        for (int i = 0; i < n; ++i)
            at[p[i]] = i;
        int x = 0;
        while (x + 1 < n && at[x] < at[x + 1])
            ++x;
        if (x + 1 >= n)
            break;
        int l = at[x + 1], r = at[x], mid = r;
        while (mid > 0 && p[mid - 1] + 1 == p[mid])
            --mid;
        std::vector<int> lens;
        int last = 0;
        for (int bound : {l, mid, r + 1, n})
            if (bound > last) {
                lens.push_back(bound - last);
                last = bound;
            }
        int end = n, w = 0;
        for (auto it = lens.rbegin(); it != lens.rend(); ++it) {
            std::copy(p.begin() + end - *it, p.begin() + end, work.begin() + w);
            end -= *it;
            w += *it;
        }
        ans.push_back(std::move(lens));
        p.swap(work);
    }
    return ans;
}
struct RewardedShortestSort {
    int swaps = 0, reward = 0;
};
inline RewardedShortestSort maximize_same_color_shortest_swaps(const std::vector<int> &p,
                                                               const std::vector<int> &color,
                                                               int cycle_limit = 1800) {
    detail::permutation(p);
    if (p.size() != color.size() || cycle_limit < 1)
        throw std::invalid_argument("colors/limit");
    int n = static_cast<int>(p.size());
    std::vector<char> seen(n);
    RewardedShortestSort ans;
    for (int i = 0; i < n; ++i)
        if (!seen[i]) {
            std::vector<int> c;
            for (int v = i; !seen[v]; v = p[v]) {
                c.push_back(color[v]);
                seen[v] = true;
            }
            int k = static_cast<int>(c.size());
            ans.swaps += k - 1;
            if (k < 2)
                continue;
            if (k > cycle_limit)
                throw std::length_error("cycle limit");
            std::vector<std::vector<int>> dp(k + 1, std::vector<int>(k + 1));
            std::map<int, std::vector<int>> ids;
            for (int l = k - 1; l >= 0; --l) {
                auto &same = ids[c[l]];
                for (int r = l + 1; r <= k; ++r) {
                    int val = dp[l + 1][r];
                    for (auto it = same.rbegin(); it != same.rend() && *it < r; ++it) {
                        int h = *it;
                        val = std::max(val, 1 + dp[l + 1][h] + dp[h][r]);
                    }
                    dp[l][r] = val;
                }
                same.push_back(l);
            }
            ans.reward += dp[0][k];
        }
    return ans;
}
inline int best_fixed_window_sort(const std::vector<int> &p, int k) {
    detail::permutation(p);
    int n = static_cast<int>(p.size());
    if (k < 1 || k > n)
        throw std::invalid_argument("window");
    int streak = 0;
    for (int i = 0; i < n; ++i) {
        streak = (i && p[i] > p[i - 1]) ? streak + 1 : 1;
        if (streak >= k)
            return i - k + 1;
    }
    int s = n - k;
    if (!s)
        return s;
    int lo = s - 1;
    while (lo > 0 && p[lo - 1] < p[lo])
        --lo;
    int mn = std::numeric_limits<int>::max();
    for (int end = s; end <= n; ++end) {
        if (end > s)
            mn = std::min(mn, p[end - 1]);
        int l = end - k;
        if (l >= lo && l < s && mn > p[s - 1])
            return l;
    }
    return s;
}
struct OrderExtremes {
    std::vector<int> least, greatest;
};
inline std::optional<OrderExtremes> permutations_with_prefix_maxima(const std::vector<int> &q) {
    int n = detail::size(q.size());
    std::set<int> low, high;
    OrderExtremes ans;
    int prev = -1;
    for (int i = 0; i < n; ++i)
        low.insert(i);
    high = low;
    for (int x : q) {
        if (x < prev || x < 0 || x >= n)
            return {};
        if (x > prev) {
            if (!low.erase(x) || !high.erase(x))
                return {};
            ans.least.push_back(x);
            ans.greatest.push_back(x);
        } else {
            auto a = low.begin(), b = high.lower_bound(x);
            if (a == low.end() || *a >= x || b == high.begin())
                return {};
            --b;
            ans.least.push_back(*a);
            ans.greatest.push_back(*b);
            low.erase(a);
            high.erase(b);
        }
        prev = x;
    }
    return ans;
}
inline std::vector<int> maximum_prefix_or_order(const std::vector<std::uint64_t> &a) {
    int n = detail::size(a.size());
    std::vector<int> ans;
    std::vector<char> used(n);
    std::uint64_t cur = 0;
    for (;;) {
        auto best = cur;
        int pick = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (cur | a[i]) > best) {
                best = cur | a[i];
                pick = i;
            }
        if (pick < 0)
            break;
        ans.push_back(pick);
        used[pick] = true;
        cur = best;
    }
    for (int i = 0; i < n; ++i)
        if (!used[i])
            ans.push_back(i);
    return ans;
}
inline std::vector<int> alternating_priority_neighborhood_draft(const std::vector<int> &priority, int k) {
    detail::permutation(priority);
    if (k < 0)
        throw std::invalid_argument("negative neighborhood");
    int n = static_cast<int>(priority.size());
    std::vector<int> at(n), pre(n), nxt(n), team(n, -1);
    for (int i = 0; i < n; ++i) {
        at[priority[i]] = i;
        pre[i] = i - 1;
        nxt[i] = i + 1;
    }
    int who = 0;
    for (int x = n - 1; x >= 0; --x) {
        int j = at[x];
        if (team[j] >= 0)
            continue;
        int l = j, r = j;
        for (int t = 0; t < k && pre[l] >= 0; ++t)
            l = pre[l];
        for (int t = 0; t < k && nxt[r] < n; ++t)
            r = nxt[r];
        for (int h = l;; h = nxt[h]) {
            team[h] = who;
            if (h == r)
                break;
        }
        if (pre[l] >= 0)
            nxt[pre[l]] = nxt[r];
        if (nxt[r] < n)
            pre[nxt[r]] = pre[l];
        who ^= 1;
    }
    return team;
}
inline std::vector<std::vector<int>> restore_unordered_triple_windows(int n,
                                                                      std::vector<std::array<int, 3>> rows) {
    if (n < 0 || n > 100000000)
        throw std::invalid_argument("n");
    if (rows.size() != static_cast<std::size_t>(std::max(0, n - 2)))
        return {};
    if (n < 3) {
        std::vector<int> a(n);
        std::iota(a.begin(), a.end(), 0);
        std::vector<std::vector<int>> out;
        do {
            out.push_back(a);
        } while (std::next_permutation(a.begin(), a.end()));
        return out;
    }
    std::vector<std::vector<int>> meet(n);
    std::map<Swap, std::vector<int>> path;
    for (int t = 0; t < n - 2; ++t) {
        auto &row = rows[t];
        std::sort(row.begin(), row.end());
        if (row[0] < 0 || row[2] >= n || row[0] == row[1] || row[1] == row[2])
            return {};
        for (int k = 0; k < 3; ++k) {
            if (meet[row[k]].size() >= 3)
                return {};
            meet[row[k]].push_back(t);
            auto &opts = path[std::minmax(row[(k + 1) % 3], row[(k + 2) % 3])];
            if (opts.size() >= 2)
                return {};
            opts.push_back(row[k]);
        }
    }
    std::vector<int> ends;
    for (int i = 0; i < n; ++i) {
        if (meet[i].empty())
            return {};
        if (meet[i].size() == 1)
            ends.push_back(i);
    }
    if (ends.size() != (n == 3 ? 3U : 2U))
        return {};
    std::vector<std::vector<int>> out;
    for (int first : ends) {
        auto row = rows[meet[first][0]];
        for (int second : row)
            if (second != first) {
                int third = row[0] ^ row[1] ^ row[2] ^ first ^ second;
                std::vector<int> v{first, second, third};
                std::vector<char> used(n);
                used[first] = used[second] = used[third] = true;
                while ((int)v.size() < n) {
                    auto &opt = path[std::minmax(v[v.size() - 2], v.back())];
                    int next = -1;
                    for (int x : opt)
                        if (!used[x])
                            next = x;
                    if (next < 0)
                        break;
                    v.push_back(next);
                    used[next] = true;
                }
                if ((int)v.size() == n)
                    out.push_back(std::move(v));
            }
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}
} // namespace eez::daily::arrangement
