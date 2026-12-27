#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastOverpayDistinctNotes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastOverpayDistinctNotes.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OverpayBundle {
    std::uint64_t amount;
    std::uint32_t count;
};
inline std::optional<OverpayBundle> least_overpay_distinct_notes(std::span<const std::uint32_t> notes,
                                                                 std::uint32_t price) {
    using U = std::uint64_t;
    if (notes.size() > 1000000)
        throw std::length_error("banknotes");
    std::optional<OverpayBundle> ans;
    unsigned mx = 0;
    U sum = 0;
    for (auto x : notes) {
        if (!x)
            throw std::invalid_argument("zero note");
        if (x >= price) {
            if (!ans || x < ans->amount)
                ans = OverpayBundle{x, 1};
        } else {
            mx = std::max(mx, x);
            sum += x;
        }
    }
    if (!price)
        return OverpayBundle{0, 0};
    if (sum < price || (ans && ans->amount == price))
        return ans;
    U lim = std::min(sum, U(price) + mx - 1);
    if (ans)
        lim = std::min(lim, ans->amount - 1);
    if (lim > 2000000)
        throw std::length_error("payment DP");
    unsigned inf = static_cast<unsigned>(notes.size()) + 1;
    std::vector<unsigned> d(lim + 1, inf);
    d[0] = 0;
    for (auto x : notes)
        if (x < price)
            for (auto y = lim + 1; y-- > x;)
                d[y] = std::min(d[y], d[y - x] + 1);
    for (U y = price; y <= lim; ++y)
        if (d[y] != inf)
            return OverpayBundle{y, d[y]};
    return ans;
}
} // namespace eez::daily
