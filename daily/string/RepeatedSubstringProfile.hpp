#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubstringProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubstringProfile.hpp.html
#include "../data-structure/UnionFind.hpp"
#include "SuffixIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class RepeatedSubstringProfile {
    struct Candidate { int rank = 0, length = 0; };
    std::vector<int> suffixes_;
    std::vector<Candidate> best_;
    static void improve(Candidate& a, Candidate b) {
        if (b.length > a.length || (b.length == a.length && b.rank < a.rank)) a = b;
    }
    void build(const SuffixIndex& idx) {
        const int n = idx.size();
        const auto sa = idx.suffix_array(), lcp = idx.adjacent_lcp();
        suffixes_.assign(sa.begin(), sa.end());
        best_.resize(std::size_t(n) + 1);
        if (!n) return;
        best_[1] = {idx.rank(0), n};
        std::vector<int> edges(lcp.size()), left(n);
        std::iota(edges.begin(), edges.end(), 0);
        std::iota(left.begin(), left.end(), 0);
        std::sort(edges.begin(), edges.end(), [&](int a, int b) { return lcp[a] > lcp[b]; });
        UnionFind dsu(static_cast<std::uint32_t>(n));
        for (int i : edges) {
            if (!lcp[i]) break;
            const int a = dsu.leader(i), b = dsu.leader(i + 1);
            if (a == b) continue;
            const int start = std::min(left[a], left[b]);
            dsu.merge(a, b);
            left[dsu.leader(a)] = start;
            improve(best_[dsu.size(a)], {start, lcp[i]});
        }
        for (int k = n; k > 1; --k) improve(best_[k - 1], best_[k]);
    }
public:
    explicit RepeatedSubstringProfile(std::string_view s) { build(SuffixIndex(s)); }
    template<std::integral T, std::size_t E>
    explicit RepeatedSubstringProfile(std::span<T, E> s) { build(SuffixIndex(s)); }

    // Lexicographically smallest longest nonempty substring with at least k occurrences.
    std::optional<std::pair<int, int>> query(std::size_t k) const {
        if (!k) throw std::invalid_argument("at least one occurrence required");
        if (k >= best_.size() || !best_[k].length) return std::nullopt;
        const auto [rank, len] = best_[k];
        const int start = suffixes_[rank];
        return std::pair{start, start + len};
    }
};

} // namespace eez::daily
