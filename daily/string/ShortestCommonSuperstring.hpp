#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSuperstring.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSuperstring.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <bit>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// One shortest byte string containing all words. Equal-length answers need not
// be lexicographically smallest. At most 18 words may remain after elimination.
inline std::string shortest_common_superstring(std::span<const std::string_view> words) {
    const auto scan = [](std::string_view text, std::string_view p, const auto& pi) {
        std::size_t k = 0;
        for (char c : text) {
            while (k && c != p[k]) k = pi[k - 1];
            if (c == p[k] && ++k == p.size()) return std::pair{true, k};
        }
        return std::pair{false, k};
    };
    std::vector<std::string_view> s;
    std::size_t sum = 0;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (words[i].empty()) continue;
        const auto pi = prefix_function(words[i]);
        bool redundant = false;
        for (std::size_t j = 0; j < words.size() && !redundant; ++j)
            if (words[j].size() > words[i].size() ||
                (j < i && words[j].size() == words[i].size()))
                redundant = scan(words[j], words[i], pi).first;
        if (redundant) continue;
        if (s.size() == 18 || words[i].size() >= std::size_t(std::numeric_limits<int>::max()) - sum)
            throw std::length_error("shortest common superstring too large");
        s.push_back(words[i]);
        sum += words[i].size();
    }
    if (s.empty()) return {};
    const unsigned k = unsigned(s.size()), full = (1u << k) - 1;
    std::vector<std::vector<int>> append(k, std::vector<int>(k));
    for (unsigned j = 0; j < k; ++j) {
        const auto pi = prefix_function(s[j]);
        for (unsigned i = 0; i < k; ++i)
            if (i != j) append[i][j] = int(s[j].size() - scan(s[i], s[j], pi).second);
    }
    constexpr auto inf = std::numeric_limits<int>::max();
    std::vector<int> dp((std::size_t(full) + 1) * k, inf);
    const auto at = [&](unsigned mask, unsigned i) -> int& { return dp[std::size_t(mask) * k + i]; };
    for (unsigned i = 0; i < k; ++i) at(1u << i, i) = int(s[i].size());
    for (unsigned mask = 1; mask <= full; ++mask)
        for (unsigned a = mask; a; a &= a - 1) {
            unsigned i = std::countr_zero(a);
            for (unsigned b = full ^ mask; b; b &= b - 1) {
                unsigned j = std::countr_zero(b);
                auto& v = at(mask | (1u << j), j);
                v = std::min(v, at(mask, i) + append[i][j]);
            }
        }
    unsigned last = 0;
    for (unsigned i = 1; i < k; ++i)
        if (at(full, i) < at(full, last)) last = i;
    std::vector<unsigned> path{last};
    for (unsigned mask = full; mask & (mask - 1);) {
        const auto next = mask ^ (1u << last);
        for (unsigned a = next; a; a &= a - 1) {
            const unsigned i = std::countr_zero(a);
            if (at(next, i) + append[i][last] == at(mask, last)) {
                path.push_back(i);
                last = i;
                break;
            }
        }
        mask = next;
    }
    std::string result(s[path.back()]);
    for (unsigned i = unsigned(path.size()) - 1; i > 0; --i) {
        const unsigned a = path[i], b = path[i - 1];
        result.append(s[b].substr(s[b].size() - append[a][b]));
    }
    return result;
}

} // namespace eez::daily
