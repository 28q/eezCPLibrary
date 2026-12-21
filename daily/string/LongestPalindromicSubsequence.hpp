#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestPalindromicSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LongestPalindromicSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct LongestPalindromicSubsequence {
    std::size_t length;
    std::vector<std::size_t> positions;
};

template<class Sequence>
LongestPalindromicSubsequence longest_palindromic_subsequence(const Sequence& s, bool traceback = true) {
    const auto n = s.size();
    if (!n) return {};
    std::vector<unsigned char> trace;
    if (traceback) {
        if (n > trace.max_size() / n) throw std::length_error("palindromic subsequence trace too large");
        trace.resize(n * n);
    }
    std::vector<std::size_t> dp(n);
    for (std::size_t i = n; i-- > 0;) {
        std::size_t old_diagonal = 0;
        dp[i] = 1;
        for (std::size_t j = i + 1; j < n; ++j) {
            const auto old = dp[j];
            unsigned char move = 0;
            if (s[i] == s[j]) dp[j] = old_diagonal + 2;
            else if (dp[j - 1] > old) { dp[j] = dp[j - 1]; move = 2; }
            else move = 1;
            if (traceback) trace[i * n + j] = move;
            old_diagonal = old;
        }
    }
    LongestPalindromicSubsequence out{dp.back(), {}};
    if (!traceback) return out;
    out.positions.resize(out.length);
    std::size_t left = 0, right = out.length;
    for (std::size_t i = 0, j = n - 1; i <= j;) {
        if (i == j) { out.positions[left] = i; break; }
        const auto move = trace[i * n + j];
        if (move == 0) { out.positions[left++] = i++; out.positions[--right] = j--; }
        else if (move == 1) ++i;
        else --j;
    }
    return out;
}

} // namespace eez::daily
