#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictNeighborAbsorption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::daily {

// One step: a strictly larger positive weight absorbs a smaller neighbor.
struct StrictNeighborAbsorptionPlan {
    struct Block {
        std::size_t first, last, pivot; // original half-open [first,last)
        std::size_t target;            // index of this block in Q
        bool left_first;
    };
    struct Step {
        std::size_t eater_index; // index in the CURRENT sequence, zero-based
        std::size_t eater_id, eaten_id; // indices in the ORIGINAL sequence
        char direction; // 'L' or 'R' relative to the eater
    };
    std::size_t count = 0; // N-M, forced for every witness
    std::vector<Block> blocks; // only nonsingleton blocks, left to right

    template<class Visit>
    void for_each_step(Visit visit) const {
        for (const auto& b : blocks) {
            auto index = b.target + (b.pivot - b.first);
            auto left = [&] {
                for (auto victim = b.pivot; victim > b.first;) {
                    visit(Step{index, b.pivot, --victim, 'L'});
                    --index;
                }
            };
            auto right = [&] {
                for (auto victim = b.pivot + 1; victim < b.last; ++victim)
                    visit(Step{index, b.pivot, victim, 'R'});
            };
            if (b.left_first) { left(); right(); }
            else { right(); left(); }
        }
    }
};

namespace strict_neighbor_absorption_detail {
template<class Seq>
void validate(const Seq& v) {
    using T = std::remove_cvref_t<decltype(v[std::size_t{}])>;
    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>
                  && std::numeric_limits<T>::digits <= 64,
                  "weights must be integer values up to 64 bits (not bool)");
    for (std::size_t i = 0; i < v.size(); ++i)
        if (v[i] <= 0) throw std::invalid_argument("weights must be positive");
}
template<class P, class Q, class Emit>
bool scan(const P& p, const Q& q, Emit emit) {
    validate(p); validate(q);
    if (q.size() > p.size()) return false;
    std::size_t end = 0;
    for (std::size_t t = 0; t < q.size(); ++t) {
        std::uint64_t remaining = static_cast<std::uint64_t>(q[t]);
        const auto first = end;
        auto pivot = first; // leftmost maximum in this block
        while (remaining) {
            if (end == p.size()) return false;
            const auto w = static_cast<std::uint64_t>(p[end]);
            if (w > remaining) return false;
            remaining -= w;
            if (p[pivot] < p[end]) pivot = end;
            ++end;
        }
        if (end - first == 1) continue;
        const bool left_first = pivot != first;
        if (!left_first) {
            // First maximum starts at the left boundary: choose the right
            // endpoint of its plateau. All equal => no legal first operation.
            while (pivot + 1 < end && p[pivot] == p[pivot + 1]) ++pivot;
            if (pivot + 1 == end) return false;
        }
        emit(StrictNeighborAbsorptionPlan::Block{first, end, pivot, t, left_first});
    }
    return end == p.size();
}
} // namespace strict_neighbor_absorption_detail

template<class P, class Q>
std::optional<std::size_t> strict_neighbor_absorption_count(const P& p, const Q& q) {
    if (!strict_neighbor_absorption_detail::scan(p, q, [](const auto&){}))
        return std::nullopt;
    return p.size() - q.size();
}
template<class P, class Q>
std::optional<StrictNeighborAbsorptionPlan>
strict_neighbor_absorption_plan(const P& p, const Q& q) {
    StrictNeighborAbsorptionPlan h;
    if (!strict_neighbor_absorption_detail::scan(p, q,
            [&](const auto& b){ h.blocks.push_back(b); }))
        return std::nullopt;
    h.count = p.size() - q.size();
    return h;
}
} // namespace eez::daily
