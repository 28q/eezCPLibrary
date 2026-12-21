#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestAbsentSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubsequence.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

// Alphabet is treated as a set. Return nullopt if it is empty.
template<std::integral T, std::integral U, std::size_t E, std::size_t F>
    requires std::same_as<std::remove_cv_t<T>, std::remove_cv_t<U>>
std::optional<std::vector<std::remove_cv_t<T>>>
shortest_absent_subsequence(std::span<T, E> text, std::span<U, F> alphabet) {
    using V = std::remove_cv_t<T>;
    const std::size_t n = text.size();
    if (n == std::numeric_limits<std::size_t>::max()) throw std::length_error("text too large");
    std::vector<V> symbols(alphabet.begin(), alphabet.end());
    std::sort(symbols.begin(), symbols.end());
    symbols.erase(std::unique(symbols.begin(), symbols.end()), symbols.end());
    if (symbols.empty()) return std::nullopt;
    std::vector<std::size_t> score(symbols.size()), next(symbols.size());
    std::vector<std::size_t> length(n + 1, 1), jump(n + 1), choice(n + 1);
    std::set<std::pair<std::size_t, std::size_t>> options;
    for (std::size_t i = 0; i < symbols.size(); ++i) options.emplace_hint(options.end(), 0, i);
    for (std::size_t i = n; i > 0; --i) {
        const auto at = std::lower_bound(symbols.begin(), symbols.end(), text[i - 1]);
        if (at != symbols.end() && *at == text[i - 1]) {
            const auto c = std::size_t(at - symbols.begin());
            options.erase({score[c], c});
            score[c] = length[i];
            next[c] = i;
            options.emplace(score[c], c);
        }
        const auto [cost, c] = *options.begin();
        length[i - 1] = cost + 1;
        choice[i - 1] = c;
        jump[i - 1] = next[c];
    }
    std::vector<V> out;
    out.reserve(length.front());
    for (std::size_t i = 0;;) {
        out.push_back(symbols[choice[i]]);
        i = jump[i];
        if (!i) break;
    }
    return out;
}

inline std::optional<std::string>
shortest_absent_subsequence(std::string_view text, std::string_view alphabet) {
    std::vector<unsigned char> a(text.begin(), text.end()), b(alphabet.begin(), alphabet.end());
    const auto out = shortest_absent_subsequence(std::span(a), std::span(b));
    if (!out) return std::nullopt;
    return std::string(out->begin(), out->end());
}

} // namespace eez::daily
