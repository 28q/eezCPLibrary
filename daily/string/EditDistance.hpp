#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/string/EditDistance.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily {

template<class A, class B>
std::size_t edit_distance(const A& a, const B& b) {
    const std::size_t n = a.size(), m = b.size();
    if (!n || !m) return std::max(n, m);
    std::vector<std::size_t> row(m + 1);
    std::iota(row.begin(), row.end(), std::size_t{0});
    for (std::size_t i = 0; i < n; ++i) {
        auto diag = row[0]++;
        for (std::size_t j = 0; j < m; ++j) {
            const auto above = row[j + 1];
            row[j + 1] = std::min({above + 1, row[j] + 1, diag + !(a[i] == b[j])});
            diag = above;
        }
    }
    return row.back();
}

template<class A, class B>
std::optional<std::size_t> edit_distance_at_most(const A& a, const B& b, std::size_t limit) {
    const std::size_t n = a.size(), m = b.size();
    if (std::max(n, m) - std::min(n, m) > limit) return std::nullopt;
    if (!n || !m) return std::max(n, m);
    if (limit >= std::max(n, m)) return edit_distance(a, b);
    const auto bad = limit + 1, width = limit >= m / 2 ? m + 1 : 2 * limit + 1;
    const auto plus = [bad](std::size_t x, bool cost) { return x < bad ? x + cost : bad; };
    std::vector<std::size_t> prev(width, bad), row(width, bad);
    std::size_t lo = 0, hi = std::min(m, limit);
    for (std::size_t j = 0; j <= hi; ++j) prev[j] = j;
    for (std::size_t i = 1; i <= n; ++i) {
        const auto nl = i - std::min(i, limit);
        const auto nr = i >= m ? m : i + std::min(limit, m - i);
        auto old = [&](std::size_t j) { return j < lo || hi < j ? bad : prev[j - lo]; };
        for (std::size_t j = nl; j <= nr; ++j) {
            if (!j) row[0] = i;
            else row[j - nl] = std::min({
                plus(old(j), true),
                plus(j == nl ? bad : row[j - nl - 1], true),
                plus(old(j - 1), !(a[i - 1] == b[j - 1]))
            });
        }
        prev.swap(row);
        lo = nl;
        hi = nr;
    }
    const auto ans = prev[m - lo];
    if (ans > limit) return std::nullopt;
    return ans;
}

enum class EditOp { Match, Replace, Erase, Insert };
struct EditAlignment {
    std::size_t distance;
    std::vector<EditOp> operations;
};

template<class A, class B>
EditAlignment edit_alignment(const A& a, const B& b) {
    const std::size_t n = a.size(), m = b.size();
    std::vector<std::vector<std::size_t>> dp(n + 1, std::vector<std::size_t>(m + 1));
    std::iota(dp[0].begin(), dp[0].end(), std::size_t{0});
    for (std::size_t i = 1; i <= n; ++i) {
        dp[i][0] = i;
        for (std::size_t j = 1; j <= m; ++j) {
            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                                 dp[i - 1][j - 1] + !(a[i - 1] == b[j - 1])});
        }
    }
    EditAlignment out{dp[n][m], {}};
    for (auto i = n, j = m; i || j;) {
        if (i && j) {
            const bool match = a[i - 1] == b[j - 1];
            if (dp[i][j] == dp[i - 1][j - 1] + !match) {
                out.operations.push_back(match ? EditOp::Match : EditOp::Replace);
                --i;
                --j;
                continue;
            }
        }
        if (i && dp[i][j] == dp[i - 1][j] + 1) {
            out.operations.push_back(EditOp::Erase);
            --i;
        } else {
            out.operations.push_back(EditOp::Insert);
            --j;
        }
    }
    std::reverse(out.operations.begin(), out.operations.end());
    return out;
}

} // namespace eez::daily
