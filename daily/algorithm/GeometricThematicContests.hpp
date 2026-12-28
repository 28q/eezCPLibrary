#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeometricThematicContests.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GeometricThematicContests.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ThematicContestPlan {
    std::uint64_t total;
    std::vector<std::pair<std::size_t, std::uint32_t>> days;
};
inline ThematicContestPlan geometric_thematic_contests(std::span<const std::uint32_t> stock,
                                                       std::uint32_t g = 2) {
    using U = std::uint64_t;
    if (g < 2)
        throw std::invalid_argument("growth factor");
    std::vector<std::size_t> p(stock.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return stock[i] < stock[j]; });
    ThematicContestPlan out{0, {}};
    if (p.empty())
        return out;
    U max = stock[p.back()], last = 1;
    for (std::size_t l = 1; l <= p.size() && last <= max; ++l) {
        U first = max, factor = 1, sum = 0;
        for (std::size_t j = 0; j < l; ++j) {
            first = std::min<U>(first, stock[p[p.size() - l + j]] / factor);
            sum += factor;
            if (j + 1 < l)
                factor *= g;
        }
        if (first * sum > out.total) {
            out.total = first * sum;
            out.days.clear();
            auto value = first;
            for (std::size_t j = 0; j < l; ++j) {
                out.days.emplace_back(p[p.size() - l + j], static_cast<std::uint32_t>(value));
                if (j + 1 < l)
                    value *= g;
            }
        }
        if (last > max / g)
            break;
        last *= g;
    }
    return out;
}
} // namespace eez::daily
