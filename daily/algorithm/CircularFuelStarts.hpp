#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFuelStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFuelStarts.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// For every starting station: minimum initial fuel for one clockwise lap with a finite tank.
inline std::vector<std::optional<std::uint32_t>>
circular_fuel_starts(std::span<const std::uint32_t> refill, std::span<const std::uint32_t> cost,
                     std::uint32_t cap) {
    using I = std::int64_t;
    transport_detail::check(refill.size() == cost.size());
    const auto n = refill.size();
    struct Part {
        I need, delta, top;
        bool ok;
    };
    Part identity{0, 0, cap, true}, no{0, 0, 0, false};
    auto then = [&](Part a, Part b) {
        if (!a.ok || !b.ok || a.top < b.need)
            return no;
        I need = std::max(a.need, b.need - a.delta);
        if (need > cap)
            return no;
        return Part{need, std::min(I(cap), a.delta + b.delta), std::min(b.top, a.top + b.delta), true};
    };
    auto station = [&](std::size_t i) {
        I gain = std::min(refill[i], cap), w = cost[i];
        return w > cap ? no : Part{std::max<I>(0, w - gain), gain - w, I(cap) - w, true};
    };
    std::vector<Part> suffix(n + 1, identity);
    for (std::size_t i = n; i--;)
        suffix[i] = then(station(i), suffix[i + 1]);
    std::vector<std::optional<std::uint32_t>> ans(n);
    auto prefix = identity;
    for (std::size_t i = 0; i < n; ++i) {
        auto s = then(suffix[i], prefix);
        if (s.ok)
            ans[i] = static_cast<std::uint32_t>(s.need);
        prefix = then(prefix, station(i));
    }
    return ans;
}
} // namespace eez::daily
