#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RenewableActivityEnergy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RenewableActivityEnergy.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RenewableEnergyPlan {
    std::uint64_t value;
    std::vector<std::uint32_t> spent;
};
inline RenewableEnergyPlan renewable_activity_energy(std::uint32_t cap, std::uint32_t recovery,
                                                     std::span<const std::uint32_t> v) {
    using U = std::uint64_t;
    std::size_t n = v.size();
    if (n > 1000000)
        throw std::length_error("activity count");
    std::vector<std::size_t> next(n, n), st;
    for (std::size_t i = n; i-- > 0;) {
        while (!st.empty() && v[st.back()] <= v[i])
            st.pop_back();
        if (!st.empty())
            next[i] = st.back();
        st.push_back(i);
    }
    RenewableEnergyPlan z{0, std::vector<std::uint32_t>(n)};
    U available = cap;
    for (std::size_t i = 0; i < n; ++i) {
        U keep = next[i] == n ? 0 : cap - std::min<U>(cap, U(recovery) * (next[i] - i));
        U use = available - std::min(available, keep), gain = use * v[i];
        if (gain > std::numeric_limits<U>::max() - z.value)
            throw std::overflow_error("energy objective");
        z.value += gain;
        z.spent[i] = static_cast<std::uint32_t>(use);
        available = std::min<U>(cap, available - use + recovery);
    }
    return z;
}
} // namespace eez::daily
