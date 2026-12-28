#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableCoverageProviders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableCoverageProviders.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t>
removable_coverage_providers(std::span<const unsigned> req,
                             const std::vector<std::vector<std::size_t>> &p) {
    auto n = p.size(), m = req.size();
    std::vector<std::size_t> last(m, n), cnt(m), z;
    for (std::size_t i = 0; i < n; ++i)
        for (auto x : p[i]) {
            if (x >= m)
                throw std::out_of_range("resource");
            if (last[x] != i) {
                last[x] = i;
                ++cnt[x];
            }
        }
    for (std::size_t x = 0; x < m; ++x)
        if (cnt[x] < req[x])
            return {};
    for (std::size_t i = 0; i < n; ++i) {
        bool ok = true;
        for (auto x : p[i])
            if (cnt[x] == req[x]) {
                ok = false;
                break;
            }
        if (ok)
            z.push_back(i);
    }
    return z;
}
} // namespace eez::daily
