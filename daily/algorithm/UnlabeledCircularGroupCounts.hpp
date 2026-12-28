#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnlabeledCircularGroupCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnlabeledCircularGroupCounts.hpp.html
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t unlabeled_circular_group_counts(std::span<const unsigned> v,
                                                     std::optional<std::uint32_t> mod = std::nullopt) {
    using U = std::uint64_t;
    unsigned n = 0;
    if (mod && !*mod)
        throw std::invalid_argument("mod");
    for (auto x : v) {
        if (!x || x > 1000000 - n)
            throw std::invalid_argument("group sizes");
        n += x;
    }
    if (!mod && n > 20)
        throw std::length_error("exact count");
    std::vector<unsigned> spf(n + 1), f(n + 1);
    std::vector<int> e(n + 1);
    for (unsigned i = 2; i <= n; ++i)
        if (!spf[i])
            for (unsigned j = i; j <= n; j += i)
                if (!spf[j])
                    spf[j] = i;
    auto factor = [&](unsigned x, int s) {
        while (x > 1) {
            auto p = spf[x];
            e[p] += s;
            x /= p;
        }
    };
    for (unsigned i = 2; i <= n; ++i)
        factor(i, 1);
    for (auto x : v) {
        factor(x, -1);
        ++f[x];
    }
    for (auto x : f)
        for (unsigned j = 2; j <= x; ++j)
            factor(j, -1);
    U z = mod ? 1 % *mod : 1;
    for (unsigned i = 2; i <= n; ++i)
        for (int j = 0; j < e[i]; ++j) {
            z *= i;
            if (mod)
                z %= *mod;
        }
    return z;
}
} // namespace eez::daily
