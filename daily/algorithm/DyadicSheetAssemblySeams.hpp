#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSheetAssemblySeams.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSheetAssemblySeams.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<long double, std::vector<std::uint64_t>>>
dyadic_sheet_assembly_seams(std::span<const std::uint64_t> a, std::span<const long double> s) {
    using U = std::uint64_t;
    if (a.size() > 60 || a.size() != s.size())
        throw std::invalid_argument("sheets");
    for (auto x : s)
        if (!std::isfinite(x) || x < 0)
            throw std::invalid_argument("seam");
    U need = 1;
    long double cost = 0;
    std::vector<U> used(a.size());
    for (std::size_t i = 0; i < a.size() && need; ++i) {
        cost += s[i] * need;
        if (!std::isfinite(cost))
            throw std::overflow_error("seams");
        need *= 2;
        used[i] = std::min(a[i], need);
        need -= used[i];
    }
    if (need)
        return std::nullopt;
    return std::pair{cost, used};
}
} // namespace eez::daily
