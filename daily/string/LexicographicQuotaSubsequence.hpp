#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicQuotaSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LexicographicQuotaSubsequence.hpp.html
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// Choose exactly the requested multiplicities. Symbols with no quota are not selected.
// Repeated quota entries are summed. Result is a list of positions, or no solution.
template<class T, class Compare = std::less<T>>
std::optional<std::vector<std::size_t>> lexicographic_quota_subsequence(
    std::span<const T> text, std::span<const std::pair<T, std::size_t>> quotas, Compare cmp = {}) {
    struct Count { std::size_t quota = 0, remaining = 0, used = 0; };
    std::map<T, Count, Compare> counts(cmp);
    std::size_t total = 0;
    for (const auto& [value, k] : quotas) {
        if (k > text.size() - total) return std::nullopt;
        if (k) counts[value].quota += k;
        total += k;
    }
    if (!total) return std::vector<std::size_t>{};
    for (const auto& v : text)
        if (const auto it = counts.find(v); it != counts.end()) ++it->second.remaining;
    for (const auto& [value, x] : counts)
        if (x.remaining < x.quota) return std::nullopt;
    std::vector<std::pair<typename decltype(counts)::iterator, std::size_t>> stack;
    stack.reserve(total);
    for (std::size_t i = 0; i < text.size(); ++i) {
        const auto it = counts.find(text[i]);
        if (it == counts.end()) continue;
        auto& x = it->second;
        --x.remaining;
        if (x.used == x.quota) continue;
        while (!stack.empty() && cmp(it->first, stack.back().first->first)) {
            auto& y = stack.back().first->second;
            if (y.used + y.remaining <= y.quota) break;
            --y.used;
            stack.pop_back();
        }
        ++x.used;
        stack.emplace_back(it, i);
    }
    std::vector<std::size_t> out;
    out.reserve(total);
    for (const auto& [it, pos] : stack) out.push_back(pos);
    return out;
}

} // namespace eez::daily
