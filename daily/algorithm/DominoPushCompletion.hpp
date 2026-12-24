#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoPushCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DominoPushCompletion.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <string>
#include <string_view>
namespace eez::daily {
struct DominoPushPlan {
    int extra;
    std::string initial;
};
// Add simultaneous initial L/R pushes to reach the specified final configuration.
inline std::optional<DominoPushPlan> domino_push_completion(std::string_view fixed,
                                                            std::string_view q) {
    using namespace transport_detail;
    check(fixed.size() == q.size());
    if (q.size() > std::size_t(std::numeric_limits<int>::max() - 2))
        throw std::length_error("domino line");
    int n = static_cast<int>(q.size());
    std::vector<int> ls(n + 1), rs(n + 1), forced(n + 1);
    for (int i = 0; i < n; ++i) {
        auto valid = [](char x) { return x == '.' || x == 'L' || x == 'R'; };
        check(valid(q[i]) && valid(fixed[i]));
        if (fixed[i] != '.' && fixed[i] != q[i])
            return std::nullopt;
        ls[i + 1] = ls[i] + (q[i] == 'L');
        rs[i + 1] = rs[i] + (q[i] == 'R');
        forced[i + 1] = forced[i] + (fixed[i] != '.');
    }
    auto gap = [&](int i, int j) {
        int l = i + 1, r = j;
        if (forced[r] != forced[l])
            return false;
        char a = i == -1 ? 'L' : q[i], b = j == n ? 'R' : q[j];
        int len = r - l;
        int lc = ls[r] - ls[l], rc = rs[r] - rs[l];
        if (a == 'L' && b == 'R')
            return lc + rc == 0;
        if (a == b)
            return (a == 'L' ? lc : rc) == len;
        int h = len / 2;
        return rs[l + h] - rs[l] == h && ls[r] - ls[r - h] == h && (!(len % 2) || q[l + h] == '.');
    };
    const int inf = n + 1;
    std::vector<int> dp(n + 2, inf), prev(n + 2);
    dp[0] = 0;
    for (int j = 0; j <= n; ++j)
        if (j == n || q[j] != '.')
            for (int i = -1; i < j; ++i)
                if (dp[i + 1] != inf) {
                    int cost = dp[i + 1] + (j != n && fixed[j] == '.');
                    if (cost < dp[j + 1] && gap(i, j)) {
                        dp[j + 1] = cost;
                        prev[j + 1] = i;
                    }
                }
    if (dp[n + 1] == inf)
        return std::nullopt;
    DominoPushPlan out{dp[n + 1], std::string(fixed)};
    for (int i = prev[n + 1]; i >= 0; i = prev[i + 1])
        out.initial[i] = q[i];
    return out;
}
} // namespace eez::daily
