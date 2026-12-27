#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedBundleQuotients.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedBundleQuotients.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PairedBundlePlan {
    std::uint64_t total;
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
};
inline PairedBundlePlan paired_bundle_quotients(std::span<const std::uint32_t> a, std::uint32_t k) {
    if (!k || a.size() % 2 || a.size() > 1000000)
        throw std::invalid_argument("even count and positive price");
    PairedBundlePlan z{0, {}};
    std::vector<std::pair<unsigned, std::size_t>> p;
    for (std::size_t i = 0; i < a.size(); ++i) {
        z.total += a[i] / k;
        p.emplace_back(a[i] % k, i);
    }
    std::sort(p.begin(), p.end());
    std::vector<std::size_t> rest;
    std::size_t l = 0, r = p.size();
    while (r - l >= 2) {
        if (std::uint64_t(p[l].first) + p[r - 1].first >= k) {
            ++z.total;
            z.pairs.emplace_back(p[l].second, p[r - 1].second);
            ++l;
            --r;
        } else
            rest.push_back(p[l++].second);
    }
    if (l < r)
        rest.push_back(p[l].second);
    for (std::size_t i = 0; i < rest.size(); i += 2)
        z.pairs.emplace_back(rest[i], rest[i + 1]);
    return z;
}
} // namespace eez::daily
