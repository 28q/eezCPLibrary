#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeVendorCompatibilityPackage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeVendorCompatibilityPackage.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ThreeVendorPackage {
    std::array<std::size_t, 3> companies;
    std::uint64_t price;
};
inline std::optional<ThreeVendorPackage>
three_vendor_compatibility_package(const std::array<std::vector<std::uint32_t>, 3> &prices,
                                   const std::array<std::vector<std::vector<std::uint8_t>>, 3> &allowed) {
    for (unsigned t = 0; t < 3; ++t) {
        if (allowed[t].size() != prices[t].size())
            throw std::invalid_argument("compatibility rows");
        for (const auto &r : allowed[t]) {
            if (r.size() != prices[(t + 1) % 3].size())
                throw std::invalid_argument("compatibility columns");
            for (auto x : r)
                if (x > 1)
                    throw std::invalid_argument("nonbinary compatibility");
        }
    }
    std::optional<ThreeVendorPackage> best;
    for (std::size_t i = 0; i < prices[0].size(); ++i)
        for (std::size_t j = 0; j < prices[1].size(); ++j)
            if (allowed[0][i][j])
                for (std::size_t k = 0; k < prices[2].size(); ++k)
                    if (allowed[1][j][k] && allowed[2][k][i]) {
                        auto v = std::uint64_t(prices[0][i]) + prices[1][j] + prices[2][k];
                        if (!best || v < best->price)
                            best = ThreeVendorPackage{{i, j, k}, v};
                    }
    return best;
}
} // namespace eez::daily
