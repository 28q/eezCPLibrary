#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html
#include "../data-structure/RangeExtremumIndex.hpp"
#include <cstddef>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Seq, class Less = std::less<>>
std::optional<std::vector<std::size_t>> lexicographic_subsequence_indices(
    const Seq& s, std::size_t k, Less less = {}) {
    const std::size_t n = s.size();
    if (k > n) return std::nullopt;
    std::vector<std::size_t> chosen;
    chosen.reserve(k);
    for (std::size_t i = 0; i < n; ++i) {
        while (!chosen.empty() && k - chosen.size() < n - i && less(s[i], s[chosen.back()]))
            chosen.pop_back();
        if (chosen.size() < k) chosen.push_back(i);
    }
    return chosen;
}

template<class T, class Less = std::less<T>>
class LexicographicSubsequenceIndex {
    RangeExtremumIndex<T, Less> extrema_;

public:
    explicit LexicographicSubsequenceIndex(std::vector<T> s, Less less = {})
        : extrema_(std::move(s), std::move(less)) {}

    int size() const { return extrema_.size(); }

    std::optional<std::vector<int>> choose(int l, int r, int k) const {
        if (l < 0 || l > r || r > size() || k < 0 || k > r - l) return std::nullopt;
        std::vector<int> out;
        out.reserve(k);
        for (; k > 0; --k) {
            const int pos = *extrema_.arg_extremum(l, r - k + 1);
            out.push_back(pos);
            l = pos + 1;
        }
        return out;
    }
};

} // namespace eez::daily
