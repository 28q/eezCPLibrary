#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyReceiptExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyReceiptExtrema.hpp.html
#include <cstdint>
#include <iterator>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ReceiptSettlement {
    std::uint64_t total;
    std::vector<std::uint32_t> daily;
};
inline std::optional<ReceiptSettlement>
daily_receipt_extrema(std::span<const std::vector<std::uint32_t>> days) {
    if (days.size() > 1000000)
        throw std::length_error("day count");
    std::multiset<std::uint32_t> pending;
    ReceiptSettlement z{0, {}};
    for (const auto &d : days) {
        pending.insert(d.begin(), d.end());
        if (pending.size() < 2)
            return std::nullopt;
        auto lo = pending.begin(), hi = std::prev(pending.end());
        auto cost = *hi - *lo;
        z.total += cost;
        z.daily.push_back(cost);
        pending.erase(lo);
        pending.erase(hi);
    }
    return z;
}
} // namespace eez::daily
