#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLabLotAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLabLotAllocation.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct LaboratoryLot {
    std::vector<std::uint32_t> first, second;
};
struct LaboratorySplitPlan {
    std::uint64_t price;
    std::vector<unsigned> first_counts;
};
inline std::optional<LaboratorySplitPlan> two_lab_lot_allocation(std::span<const LaboratoryLot> lots,
                                                                 unsigned first_quota) {
    using U = std::uint64_t;
    if (lots.size() > 1000)
        throw std::length_error("lots");
    unsigned n = 0;
    for (const auto &lot : lots) {
        if (lot.first.empty() || lot.first.size() != lot.second.size())
            throw std::invalid_argument("price menus");
        if (lot.first.size() - 1 > 3000 - n)
            throw std::length_error("samples");
        n += static_cast<unsigned>(lot.first.size() - 1);
    }
    if (first_quota > n)
        return std::nullopt;
    auto inf = std::numeric_limits<U>::max();
    std::vector<U> d(first_quota + 1, inf);
    std::vector<std::vector<unsigned>> pred(lots.size(), std::vector<unsigned>(first_quota + 1));
    d[0] = 0;
    for (std::size_t i = 0; i < lots.size(); ++i) {
        std::vector<U> e(first_quota + 1, inf);
        auto &l = lots[i];
        unsigned m = static_cast<unsigned>(l.first.size() - 1);
        for (unsigned t = 0; t <= first_quota; ++t)
            if (d[t] != inf)
                for (unsigned y = 0; y <= m && y <= first_quota - t; ++y) {
                    auto price = d[t] + l.first[y] + l.second[m - y];
                    if (price < e[t + y]) {
                        e[t + y] = price;
                        pred[i][t + y] = y;
                    }
                }
        d.swap(e);
    }
    LaboratorySplitPlan z{d[first_quota], std::vector<unsigned>(lots.size())};
    auto t = first_quota;
    for (auto i = lots.size(); i--;) {
        auto y = pred[i][t];
        z.first_counts[i] = y;
        t -= y;
    }
    return z;
}
} // namespace eez::daily
