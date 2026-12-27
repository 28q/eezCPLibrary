#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompatiblePortPurchases.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompatiblePortPurchases.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PortPurchasePlan {
    std::uint64_t cost;
    std::vector<std::pair<std::size_t, bool>> devices;
};
inline PortPurchasePlan compatible_port_purchases(std::span<const std::pair<unsigned, std::uint32_t>> a,
                                                  std::span<const std::size_t> dedicated,
                                                  std::size_t universal) {
    if (a.size() > 1000000)
        throw std::length_error("device count");
    std::vector<std::size_t> p(a.size()), left(dedicated.begin(), dedicated.end()), rest;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i].first >= left.size())
            throw std::out_of_range("connector type");
        p[i] = i;
    }
    std::sort(p.begin(), p.end(),
              [&](auto x, auto y) { return a[x].second != a[y].second ? a[x].second < a[y].second : x < y; });
    PortPurchasePlan z{0, {}};
    for (auto i : p) {
        auto t = a[i].first;
        if (left[t]) {
            --left[t];
            z.cost += a[i].second;
            z.devices.emplace_back(i, false);
        } else
            rest.push_back(i);
    }
    for (std::size_t j = 0; j < std::min(rest.size(), universal); ++j) {
        z.cost += a[rest[j]].second;
        z.devices.emplace_back(rest[j], true);
    }
    return z;
}
} // namespace eez::daily
