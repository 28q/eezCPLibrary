#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SubsetParetoIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html
// Meet-in-the-middle signed knapsack with ordered witness ties.

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class SubsetParetoIndex {
public:
    using Wide = __int128_t;
    struct Item { std::int64_t weight, value; };
    struct Result { Wide used_weight, value; std::uint64_t mask; };

    SubsetParetoIndex(std::span<const Item> items, std::size_t budget) {
        if (items.size() > 64) throw std::invalid_argument("SubsetParetoIndex: too many items");
        if (budget == 0) throw std::length_error("SubsetParetoIndex: zero frontier budget");
        const auto mid = items.size() / 2;
        left_ = build(items.first(mid), 0, budget);
        right_ = build(items.subspan(mid), mid, budget);
    }

    [[nodiscard]] std::optional<Result> best(Wide capacity) const {
        std::optional<Result> ans;
        std::size_t j = right_.size();
        for (const auto& left : left_) {
            while (j != 0 && left.used_weight + right_[j - 1].used_weight > capacity) --j;
            if (j == 0) break;
            const auto& right = right_[j - 1];
            const Result next{left.used_weight + right.used_weight,
                              left.value + right.value, left.mask | right.mask};
            if (!ans || preferred(next, *ans)) ans = next;
        }
        return ans;
    }

private:
    std::vector<Result> left_, right_;

    static bool preferred(const Result& x, const Result& y) {
        return x.value > y.value || (x.value == y.value && x.mask < y.mask);
    }

    static std::vector<Result> build(std::span<const Item> items, std::size_t offset,
                                     std::size_t budget) {
        std::vector<Result> old(1);
        for (const auto item : items) {
            const auto bit = std::uint64_t(1) << offset++;
            std::vector<Result> next;
            // Each stream contributes at most old.size() entries.
            next.reserve(old.size() + std::min(old.size(), budget - old.size()));
            std::size_t i = 0, j = 0;
            while (i < old.size() || j < old.size()) {
                const Wide w = j == old.size() ? 0 : old[j].used_weight + item.weight;
                Result candidate;
                if (j == old.size() || (i < old.size() && old[i].used_weight < w)) {
                    candidate = old[i++];
                } else {
                    candidate = {w, old[j].value + item.value, old[j].mask | bit};
                    ++j;
                    if (i < old.size() && old[i].used_weight == w) {
                        if (preferred(old[i], candidate)) candidate = old[i];
                        ++i;
                    }
                }
                if (next.empty() || preferred(candidate, next.back())) {
                    if (next.size() == budget)
                        throw std::length_error("SubsetParetoIndex: frontier budget exceeded");
                    next.push_back(candidate);
                }
            }
            old.swap(next);
        }
        return old;
    }
};

}  // namespace eez::daily
