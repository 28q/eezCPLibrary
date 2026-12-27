#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictFeatureDominance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictFeatureDominance.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {
struct FeaturePricedProduct {
    std::uint64_t price;
    std::vector<std::uint32_t> features;
};
inline std::optional<std::pair<std::size_t, std::size_t>>
strict_feature_dominance(std::vector<FeaturePricedProduct> p) {
    for (auto &x : p) {
        auto &f = x.features;
        std::sort(f.begin(), f.end());
        f.erase(std::unique(f.begin(), f.end()), f.end());
    }
    for (std::size_t i = 0; i < p.size(); ++i) {
        for (std::size_t j = 0; j < p.size(); ++j) {
            auto const &a = p[i];
            auto const &b = p[j];
            if (b.price > a.price || a.features.size() > b.features.size() ||
                (a.price == b.price && a.features.size() == b.features.size()))
                continue;
            if (std::includes(b.features.begin(), b.features.end(), a.features.begin(), a.features.end()))
                return std::pair{i, j};
        }
    }
    return std::nullopt;
}
} // namespace eez::daily
