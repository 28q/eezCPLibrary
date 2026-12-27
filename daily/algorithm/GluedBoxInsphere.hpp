#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GluedBoxInsphere.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GluedBoxInsphere.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct GluedBoxSphere {
    std::uint64_t diameter;
    std::vector<std::size_t> boxes;
};
inline std::optional<GluedBoxSphere> glued_box_insphere(std::span<const std::array<std::uint32_t, 3>> v) {
    if (v.empty())
        return std::nullopt;
    GluedBoxSphere best{0, {}};
    for (std::size_t i = 0; i < v.size(); ++i) {
        auto d = *std::min_element(v[i].begin(), v[i].end());
        if (!d)
            throw std::invalid_argument("positive sides");
        if (d > best.diameter)
            best = {d, {i}};
    }
    using P = std::pair<std::uint32_t, std::uint32_t>;
    std::map<P, std::pair<std::uint32_t, std::size_t>> h;
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::array<P, 3> face;
        for (unsigned t = 0; t < 3; ++t) {
            auto p = std::minmax(v[i][(t + 1) % 3], v[i][(t + 2) % 3]);
            face[t] = p;
            auto it = h.find(face[t]);
            if (it != h.end()) {
                auto d = std::min<std::uint64_t>(p.first, std::uint64_t(it->second.first) + v[i][t]);
                if (d > best.diameter)
                    best = {d, {it->second.second, i}};
            }
        }
        for (unsigned t = 0; t < 3; ++t) {
            auto &p = h[face[t]];
            if (v[i][t] > p.first)
                p = {v[i][t], i};
        }
    }
    return best;
}
} // namespace eez::daily
