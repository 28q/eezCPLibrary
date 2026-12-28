#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::size_t>
gift_box_or_upgrade_allocation(std::vector<std::uint32_t> boxes,
                               std::vector<std::array<std::uint32_t, 3>> people, std::uint64_t budget) {
    if (boxes.size() > 1000000 || people.size() > 1000000)
        throw std::length_error("gift size");
    std::uint64_t base = 0;
    for (auto [x, y, z] : people) {
        (void)x;
        if (y > z)
            throw std::invalid_argument("cost");
        base += y;
    }
    if (base > budget)
        return std::nullopt;
    budget -= base;
    std::sort(boxes.begin(), boxes.end());
    std::sort(people.begin(), people.end());
    std::priority_queue<std::uint32_t> q;
    std::size_t at = 0, happy = 0;
    for (auto b : boxes) {
        while (at < people.size() && people[at][0] <= b) {
            auto p = people[at++];
            q.push(p[2] - p[1]);
        }
        if (!q.empty()) {
            q.pop();
            ++happy;
        }
    }
    std::vector<std::uint32_t> rest;
    while (!q.empty()) {
        rest.push_back(q.top());
        q.pop();
    }
    while (at < people.size()) {
        auto p = people[at++];
        rest.push_back(p[2] - p[1]);
    }
    std::sort(rest.begin(), rest.end());
    for (auto x : rest) {
        if (x > budget)
            break;
        budget -= x;
        ++happy;
    }
    return happy;
}
} // namespace eez::daily
