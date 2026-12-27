#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BugBudgetLineAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BugBudgetLineAllocation.hpp.html
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t bug_budget_line_allocation(std::span<const unsigned> bugs, unsigned lines, unsigned cap,
                                                std::uint32_t mod) {
    if (!mod || bugs.size() > 500 || lines > 500 || cap > 500)
        throw std::invalid_argument("line allocation limits");
    std::vector<std::vector<std::uint32_t>> d(lines + 1, std::vector<std::uint32_t>(cap + 1));
    d[0][0] = 1 % mod;
    for (auto b : bugs)
        if (b <= cap)
            for (unsigned l = 1; l <= lines; ++l)
                for (unsigned s = b; s <= cap; ++s)
                    d[l][s] = static_cast<std::uint32_t>((std::uint64_t(d[l][s]) + d[l - 1][s - b]) % mod);
    std::uint64_t z = 0;
    for (auto v : d[lines])
        z += v;
    return static_cast<std::uint32_t>(z % mod);
}
} // namespace eez::daily
