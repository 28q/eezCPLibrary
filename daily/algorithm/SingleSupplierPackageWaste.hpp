#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSupplierPackageWaste.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSupplierPackageWaste.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_supplier_waste_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_supplier_waste_detail
inline std::optional<std::pair<std::size_t, std::uint64_t>>
minimum_supplier_waste(std::span<const std::uint32_t> packages,
                       std::span<const std::vector<std::uint32_t>> catalogs) {
    using namespace minimum_supplier_waste_detail;

    check(packages.size());
    check(catalogs.size());
    std::vector<std::uint32_t> a(packages.begin(), packages.end());
    std::sort(a.begin(), a.end());
    std::vector<U> pref{0};
    for (U x : a)
        pref.push_back(pref.back() + x);
    std::optional<std::pair<std::size_t, U>> best;
    for (std::size_t i = 0; i < catalogs.size(); ++i) {
        auto boxes = catalogs[i];
        check(boxes.size());
        std::sort(boxes.begin(), boxes.end());
        U waste = 0;
        std::size_t j = 0;
        for (U x : boxes) {
            auto k = std::size_t(std::upper_bound(a.begin() + j, a.end(), x) - a.begin());
            waste += U(k - j) * x - (pref[k] - pref[j]);
            j = k;
            if (j == a.size())
                break;
        }
        if (j == a.size() && (!best || waste < best->second))
            best = std::pair{i, waste};
    }
    return best;
}
} // namespace eez::daily
