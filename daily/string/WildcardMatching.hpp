#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WildcardMatching.hpp.html
#include "../convolution/ntt998.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

enum class WildcardSide { both, pattern_only };

// Returns one bit per possible alignment, including all N+1 boundaries for an empty pattern.
inline std::vector<bool> wildcard_matches(std::string_view text, std::string_view pattern,
                                          char wildcard = '?', WildcardSide side = WildcardSide::both) {
    const auto n = text.size(), m = pattern.size();
    if (!m) return std::vector<bool>(n + 1, true);
    if (m > n) return {};
    std::vector<bool> answer(n - m + 1, true);
    const auto is_text_wild = [&](char c) { return side == WildcardSide::both && c == wildcard; };
    if (std::min(m, answer.size()) <= 8) {
        for (std::size_t i = 0; i < answer.size(); ++i)
            for (std::size_t j = 0; j < m; ++j)
                if (pattern[j] != wildcard && !is_text_wild(text[i + j]) && text[i + j] != pattern[j]) {
                    answer[i] = false;
                    break;
                }
        return answer;
    }
    if (m > ntt998::max_size || n > ntt998::max_size - (m - 1))
        throw std::length_error("wildcard convolution is too large");

    std::array<int, 256> code;
    code.fill(-1);
    int sigma = 0;
    const auto encode = [&](unsigned char c) {
        if (code[c] < 0) code[c] = sigma++;
        return code[c];
    };
    std::vector<int> a(n), b(m), ak(n), bk(m);
    for (std::size_t i = 0; i < n; ++i)
        if ((ak[i] = !is_text_wild(text[i]))) a[i] = encode(static_cast<unsigned char>(text[i]));
    for (std::size_t i = 0; i < m; ++i)
        if ((bk[m - 1 - i] = pattern[i] != wildcard)) b[m - 1 - i] = encode(static_cast<unsigned char>(pattern[i]));
    if (sigma <= 1) return answer;
    const bool a_known = std::all_of(ak.begin(), ak.end(), [](int x) { return x != 0; });
    const bool b_known = std::all_of(bk.begin(), bk.end(), [](int x) { return x != 0; });
    const bool split = std::uint64_t(sigma - 1) * (sigma - 1) * m >= ntt998::mod;
    // Each digit has mismatch score at most 15^2*m. Under the NTT size bound and m<=n it is < mod.
    for (int shift = 0; shift <= (split ? 4 : 0); shift += 4) {
        std::vector<int> x(n), y(m), xx(n), yy(m);
        for (std::size_t i = 0; i < n; ++i) {
            x[i] = split ? (a[i] >> shift) & 15 : a[i];
            xx[i] = x[i] * x[i];
        }
        for (std::size_t i = 0; i < m; ++i) {
            y[i] = split ? (b[i] >> shift) & 15 : b[i];
            yy[i] = y[i] * y[i];
        }
        std::vector<std::int64_t> score(answer.size());
        const auto apply = [&](const std::vector<int>& u, const std::vector<int>& v, int mul) {
            const auto c = ntt998::convolution_mod(u, v);
            for (std::size_t i = 0; i < score.size(); ++i) score[i] += std::int64_t(mul) * c[i + m - 1];
        };
        apply(x, y, -2);
        if (!b_known) apply(xx, bk, 1);
        else {
            std::int64_t win = 0;
            for (std::size_t j = 0; j < m; ++j) win += xx[j];
            for (std::size_t i = 0; i < score.size(); ++i) {
                score[i] += win;
                if (i + 1 < score.size()) win += xx[i + m] - xx[i];
            }
        }
        if (!a_known) apply(ak, yy, 1);
        else {
            std::int64_t sum = 0;
            for (int z : yy) sum += z;
            for (auto& z : score) z += sum;
        }
        for (std::size_t i = 0; i < score.size(); ++i)
            answer[i] = answer[i] && score[i] % ntt998::mod == 0;
    }
    return answer;
}

} // namespace eez::daily
