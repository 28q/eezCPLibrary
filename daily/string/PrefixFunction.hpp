#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixFunction.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html
#include <cstddef>
#include <numeric>
#include <vector>

namespace eez::daily {

template<class Seq>
std::vector<std::size_t> prefix_function(const Seq& s) {
    const std::size_t n = s.size();
    std::vector<std::size_t> pi(n);
    for (std::size_t i = 1; i < n; ++i) {
        auto k = pi[i - 1];
        while (k && !(s[i] == s[k])) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

template<class Text, class Pattern>
std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern) {
    const std::size_t n = text.size(), m = pattern.size();
    if (!m) {
        std::vector<std::size_t> out(n + 1);
        std::iota(out.begin(), out.end(), std::size_t{0});
        return out;
    }
    if (m > n) return {};
    const auto pi = eez::daily::prefix_function(pattern);
    std::vector<std::size_t> out;
    for (std::size_t i = 0, k = 0; i < n; ++i) {
        while (k && !(text[i] == pattern[k])) k = pi[k - 1];
        if (text[i] == pattern[k]) ++k;
        if (k == m) {
            out.push_back(i + 1 - m);
            k = pi[k - 1];
        }
    }
    return out;
}

} // namespace eez::daily
