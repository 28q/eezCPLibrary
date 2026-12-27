#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDialConsensus.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDialConsensus.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DialConsensus {
    std::uint64_t steps;
    std::uint32_t position;
};
inline DialConsensus cyclic_dial_consensus(std::uint32_t m, std::vector<std::uint32_t> a) {
    if (!m || m > 1000000000 || a.size() > 1000000)
        throw std::out_of_range("dial sizes");
    for (auto x : a)
        if (x >= m)
            throw std::out_of_range("dial position");
    if (a.empty())
        return {0, 0};
    using U = std::uint64_t;
    std::sort(a.begin(), a.end());
    std::size_t n = a.size();
    a.reserve(2 * n);
    for (std::size_t i = 0; i < n; ++i)
        a.push_back(a[i] + m);
    std::vector<U> ps(a.size() + 1);
    for (std::size_t i = 0; i < a.size(); ++i)
        ps[i + 1] = ps[i] + a[i];
    DialConsensus best{std::numeric_limits<U>::max(), 0};
    std::size_t j = 0;
    for (std::size_t i = 0; i < n; ++i) {
        while (j < i + n && a[j] - a[i] <= m / 2)
            ++j;
        U v = ps[j] - ps[i] - U(j - i) * a[i] + U(i + n - j) * (a[i] + m) - (ps[i + n] - ps[j]);
        if (v < best.steps)
            best = {v, a[i]};
    }
    return best;
}
} // namespace eez::daily
