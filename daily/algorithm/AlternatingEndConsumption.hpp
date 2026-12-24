#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingEndConsumption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingEndConsumption.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EndConsumptionTurn {
    std::size_t left, right;
    bool from_left;
    std::int64_t amount;
};
// Alternate taking a shortest nonempty prefix/suffix whose mass exceeds the last
// turn's mass, or all remaining entries if that threshold cannot be exceeded.
inline std::optional<std::vector<EndConsumptionTurn>>
alternating_end_consumption(std::span<const int> p) {
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("candy length");
    for (int x : p)
        if (x <= 0)
            return std::nullopt;
    std::vector<EndConsumptionTurn> out;
    std::size_t l = 0, r = p.size();
    std::int64_t last = 0;
    bool left = true;
    while (l < r) {
        const auto a = l, b = r;
        std::int64_t sum = 0;
        do {
            sum += left ? p[l++] : p[--r];
        } while (l < r && sum <= last);
        out.push_back({left ? a : r, left ? l : b, left, sum});
        last = sum;
        left = !left;
    }
    return out;
}
} // namespace eez::daily
