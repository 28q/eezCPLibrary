#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnderstudyRolePairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnderstudyRolePairing.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UnderstudyPairing {
    long double probability = 1, log_probability = 0;
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
};
inline UnderstudyPairing understudy_role_pairing(std::span<const long double> p) {
    if (p.size() % 2)
        throw std::invalid_argument("even performer count");
    for (auto x : p)
        if (!(x >= 0 && x <= 1))
            throw std::invalid_argument("absence in [0,1]");
    std::vector<std::size_t> ix(p.size());
    std::iota(ix.begin(), ix.end(), std::size_t(0));
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return p[i] < p[j]; });
    UnderstudyPairing z;
    for (std::size_t i = 0; i < p.size() / 2; ++i) {
        auto a = ix[i], b = ix[p.size() - 1 - i];
        z.pairs.emplace_back(a, b);
        z.log_probability += std::log1p(-p[a] * p[b]);
    }
    z.probability = std::exp(z.log_probability);
    return z;
}
} // namespace eez::daily
