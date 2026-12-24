#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMountainUnderCaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMountainUnderCaps.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CappedMountainPlan {
    std::size_t peak;
    std::uint64_t decreases;
    std::vector<int> result;
};
// Lower entries, minimizing total units, until the profile is weakly rising then weakly falling.
inline CappedMountainPlan maximum_mountain_under_caps(std::span<const int> p) {
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("mountain length");
    if (p.empty())
        return {0, 0, {}};
    const int n = int(p.size());
    std::vector<std::int64_t> a(n), b(n);
    std::vector<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && p[st.back()] >= p[i])
            st.pop_back();
        const int j = st.empty() ? -1 : st.back();
        a[i] = (j < 0 ? 0 : a[j]) + std::int64_t(p[i]) * (i - j);
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && p[st.back()] >= p[i])
            st.pop_back();
        const int j = st.empty() ? n : st.back();
        b[i] = (j == n ? 0 : b[j]) + std::int64_t(p[i]) * (j - i);
        st.push_back(i);
    }
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] - p[i] + b[i] > a[best] - p[best] + b[best])
            best = i;
    CappedMountainPlan out{std::size_t(best), 0, {p.begin(), p.end()}};
    for (int i = best; i > 0; --i)
        out.result[i - 1] = std::min(out.result[i - 1], out.result[i]);
    for (int i = best + 1; i < n; ++i)
        out.result[i] = std::min(out.result[i], out.result[i - 1]);
    for (int i = 0; i < n; ++i)
        out.decreases += std::uint64_t(std::int64_t(p[i]) - out.result[i]);
    return out;
}
} // namespace eez::daily
