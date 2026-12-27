#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousUnitThresholds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousUnitThresholds.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class HomogeneousUnitThresholds {
    std::vector<std::uint64_t> best_;

  public:
    HomogeneousUnitThresholds(unsigned c, std::span<const std::pair<unsigned, std::uint64_t>> a) {
        if (c > 1000000)
            throw std::length_error("budget limit");
        std::vector<std::uint64_t> one(c + 1);
        for (auto [p, q] : a) {
            if (!p || q > 1000000000000ULL)
                throw std::invalid_argument("price and quality bounds");
            if (p <= c)
                one[p] = std::max(one[p], q);
        }
        best_.resize(c + 1);
        for (unsigned p = 1; p <= c; ++p)
            if (one[p])
                for (unsigned v = p; v <= c; v += p)
                    best_[v] = std::max(best_[v], one[p] * (v / p));
        for (unsigned k = 1; k <= c; ++k)
            best_[k] = std::max(best_[k], best_[k - 1]);
    }
    std::optional<unsigned> above(std::uint64_t threshold) const {
        auto it = std::upper_bound(best_.begin(), best_.end(), threshold);
        if (it == best_.end())
            return std::nullopt;
        return static_cast<unsigned>(it - best_.begin());
    }
};
} // namespace eez::daily
