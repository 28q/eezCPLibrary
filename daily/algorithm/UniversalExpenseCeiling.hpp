#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalExpenseCeiling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalExpenseCeiling.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> universal_expense_ceiling(std::vector<std::uint64_t> a,
                                                              std::uint64_t budget) {
    std::sort(a.begin(), a.end());
    for (std::size_t i = 0; i < a.size(); ++i) {
        auto x = budget / (a.size() - i);
        if (x < a[i])
            return x;
        budget -= a[i];
    }
    return std::nullopt;
}
} // namespace eez::daily
