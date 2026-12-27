#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLotTypeMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLotTypeMatching.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TypedShipmentLot {
    std::uint64_t count;
    std::int32_t type;
};
inline std::uint64_t ordered_lot_type_matches(std::span<const TypedShipmentLot> a,
                                              std::span<const TypedShipmentLot> b) {
    using U = std::uint64_t;
    for (auto v : {a, b}) {
        if (v.size() > 120)
            throw std::length_error("lot count");
        for (auto p : v)
            if (p.count > 100000000000000ULL)
                throw std::out_of_range("lot quantity");
    }
    std::vector<std::vector<U>> d(a.size() + 1, std::vector<U>(b.size() + 1));
    for (std::size_t i = 1; i <= a.size(); ++i)
        for (std::size_t j = 1; j <= b.size(); ++j) {
            auto &z = d[i][j];
            z = std::max(d[i - 1][j], d[i][j - 1]);
            auto t = a[i - 1].type;
            if (t != b[j - 1].type)
                continue;
            U x = 0;
            for (auto p = i; p--;) {
                if (a[p].type != t)
                    continue;
                x += a[p].count;
                U y = 0;
                for (auto q = j; q--;) {
                    if (b[q].type != t)
                        continue;
                    y += b[q].count;
                    z = std::max(z, d[p][q] + std::min(x, y));
                }
            }
        }
    return d.back().back();
}
} // namespace eez::daily
