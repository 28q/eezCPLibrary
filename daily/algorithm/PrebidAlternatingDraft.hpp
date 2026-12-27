#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrebidAlternatingDraft.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrebidAlternatingDraft.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PrebidDraftPlan {
    std::uint64_t gap;
    std::vector<std::uint32_t> added;
};
inline PrebidDraftPlan prebid_alternating_draft(std::span<const std::uint32_t> a, std::uint64_t budget) {
    if (a.size() > 1000000)
        throw std::length_error("draft size");
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto x, auto y) { return a[x] > a[y]; });
    PrebidDraftPlan z{p.size() % 2 ? a[p.back()] : 0, std::vector<std::uint32_t>(p.size())};
    for (std::size_t i = 1; i < p.size(); i += 2) {
        auto gap = a[p[i - 1]] - a[p[i]];
        auto use = std::min<std::uint64_t>(budget, gap);
        budget -= use;
        z.added[p[i]] = static_cast<std::uint32_t>(use);
        z.gap += gap - use;
    }
    return z;
}
} // namespace eez::daily
