#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParameterizedMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ParameterizedMatching.hpp.html
#include <array>
#include <cstddef>
#include <map>
#include <numeric>
#include <span>
#include <string_view>
#include <type_traits>
#include <vector>

namespace eez::daily {

namespace parameterized_matching_detail {
inline std::vector<std::size_t> previous(std::string_view s) {
    std::array<std::size_t, 256> pos{};
    std::vector<std::size_t> out(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        auto& p = pos[static_cast<unsigned char>(s[i])];
        out[i] = p ? i + 1 - p : 0;
        p = i + 1;
    }
    return out;
}

template<class T, std::size_t E>
std::vector<std::size_t> previous(std::span<T, E> s) {
    std::map<std::remove_cv_t<T>, std::size_t> pos;
    std::vector<std::size_t> out(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        auto [p, is_new] = pos.try_emplace(s[i], i);
        if (!is_new) {
            out[i] = i - p->second;
            p->second = i;
        }
    }
    return out;
}
} // namespace parameterized_matching_detail

// Matches equality patterns, not the actual symbol values.
template<class Text, class Pattern>
std::vector<std::size_t> parameterized_occurrences(const Text& text, const Pattern& pattern) {
    const std::size_t n = text.size(), m = pattern.size();
    if (!m) {
        std::vector<std::size_t> out(n + 1);
        std::iota(out.begin(), out.end(), std::size_t{0});
        return out;
    }
    if (m > n) return {};
    const auto p = parameterized_matching_detail::previous(pattern);
    const auto t = parameterized_matching_detail::previous(text);
    const auto ok = [&](std::size_t k, std::size_t d) {
        return p[k] == 0 ? (d == 0 || d > k) : p[k] == d;
    };
    std::vector<std::size_t> pi(m), out;
    for (std::size_t i = 1, k = 0; i < m; ++i) {
        while (k && !ok(k, p[i])) k = pi[k - 1];
        if (ok(k, p[i])) ++k;
        pi[i] = k;
    }
    for (std::size_t i = 0, k = 0; i < n; ++i) {
        while (k && !ok(k, t[i])) k = pi[k - 1];
        if (ok(k, t[i])) ++k;
        if (k == m) {
            out.push_back(i + 1 - m);
            k = pi[k - 1];
        }
    }
    return out;
}

} // namespace eez::daily
