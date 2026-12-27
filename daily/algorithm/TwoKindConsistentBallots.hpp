#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoKindConsistentBallots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoKindConsistentBallots.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../graph/BipartiteMatching.hpp"

namespace eez::daily {
struct KeepRejectBallot {
    bool keep_first;
    std::uint32_t keep, discard;
};
inline std::vector<std::size_t> two_kind_consistent_ballots(std::span<const KeepRejectBallot> v) {
    if (v.size() > 2000)
        throw std::length_error("ballots");
    std::vector<std::size_t> a, b;
    for (std::size_t i = 0; i < v.size(); ++i)
        (v[i].keep_first ? a : b).push_back(i);
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < int(a.size()); ++i)
        for (int j = 0; j < int(b.size()); ++j)
            if (v[a[i]].keep == v[b[j]].discard || v[a[i]].discard == v[b[j]].keep)
                edges.emplace_back(i, j);
    auto m = bipartite_matching(static_cast<int>(a.size()), static_cast<int>(b.size()), edges);
    std::vector<bool> omit(v.size());
    for (auto i : m.left_cover)
        omit[a[i]] = true;
    for (auto j : m.right_cover)
        omit[b[j]] = true;
    std::vector<std::size_t> out;
    for (std::size_t i = 0; i < v.size(); ++i)
        if (!omit[i])
            out.push_back(i);
    return out;
}
} // namespace eez::daily
