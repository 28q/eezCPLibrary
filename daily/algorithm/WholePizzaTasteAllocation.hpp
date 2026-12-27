#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholePizzaTasteAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WholePizzaTasteAllocation.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PizzaTasteDemand {
    std::uint32_t servings, first, second;
};
struct WholePizzaPlan {
    std::uint64_t value, first_boxes, second_boxes;
    std::vector<std::uint32_t> first_slices;
};
inline WholePizzaPlan whole_pizza_tastes(std::uint32_t s, std::span<const PizzaTasteDemand> a) {
    using U = std::uint64_t;
    if (!s || s > 1000000 || a.size() > 1000000)
        throw std::invalid_argument("pizza size limits");
    std::array<U, 2> group{};
    std::array<std::vector<std::pair<unsigned, std::size_t>>, 2> ord;
    WholePizzaPlan z{0, 0, 0, {}};
    for (std::size_t i = 0; i < a.size(); ++i) {
        auto [n, x, y] = a[i];
        if (std::max({n, x, y}) > 1000000)
            throw std::out_of_range("pizza demand/value");
        unsigned side = x >= y ? 0 : 1;
        group[side] += n;
        z.value += U(n) * std::max(x, y);
        z.first_slices.push_back(side ? 0 : n);
        ord[side].emplace_back(x >= y ? x - y : y - x, i);
    }
    auto ceil = [&](U k) { return (k + s - 1) / s; };
    if (ceil(group[0]) + ceil(group[1]) > ceil(group[0] + group[1])) {
        std::array<U, 2> loss{};
        for (unsigned g = 0; g < 2; ++g) {
            std::sort(ord[g].begin(), ord[g].end());
            auto left = group[g] % s;
            for (auto [delta, i] : ord[g]) {
                auto t = std::min<U>(left, a[i].servings);
                loss[g] += delta * t;
                left -= t;
                if (!left)
                    break;
            }
        }
        unsigned g = loss[0] <= loss[1] ? 0 : 1;
        auto left = group[g] % s;
        group[g] -= left;
        group[g ^ 1] += left;
        z.value -= loss[g];
        for (auto [delta, i] : ord[g]) {
            (void)delta;
            auto t = static_cast<unsigned>(std::min<U>(left, a[i].servings));
            if (g)
                z.first_slices[i] += t;
            else
                z.first_slices[i] -= t;
            left -= t;
            if (!left)
                break;
        }
    }
    z.first_boxes = ceil(group[0]);
    z.second_boxes = ceil(group[1]);
    return z;
}
} // namespace eez::daily
