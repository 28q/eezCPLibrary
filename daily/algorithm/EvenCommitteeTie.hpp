#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenCommitteeTie.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenCommitteeTie.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EvenCommitteePlan {
    long double probability = 0;
    std::vector<std::size_t> members;
};
inline EvenCommitteePlan even_committee_tie(std::span<const long double> p, std::size_t k) {
    if (k % 2 || k > p.size() || k > 1000)
        throw std::invalid_argument("even feasible committee <=1000");
    for (auto x : p)
        if (!(x >= 0 && x <= 1))
            throw std::out_of_range("probability");
    std::vector<std::size_t> ix(p.size());
    std::iota(ix.begin(), ix.end(), std::size_t(0));
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return p[i] < p[j]; });
    auto pmf = [&](bool rev) {
        std::vector<std::vector<long double>> f(k + 1, std::vector<long double>(k / 2 + 1));
        f[0][0] = 1;
        for (std::size_t i = 0; i < k; ++i) {
            auto q = p[ix[rev ? ix.size() - 1 - i : i]];
            for (std::size_t j = 0; j <= k / 2; ++j)
                f[i + 1][j] = f[i][j] * (1 - q) + (j ? f[i][j - 1] * q : 0);
        }
        return f;
    };
    auto a = pmf(false), b = pmf(true);
    long double hi = -1;
    std::size_t choose = 0;
    for (std::size_t i = 0; i <= k; ++i) {
        long double prob = 0;
        for (std::size_t j = 0; j <= k / 2; ++j)
            prob += a[i][j] * b[k - i][k / 2 - j];
        if (prob > hi) {
            hi = prob;
            choose = i;
        }
    }
    EvenCommitteePlan z;
    z.probability = hi;
    z.members.insert(z.members.end(), ix.begin(), ix.begin() + choose);
    z.members.insert(z.members.end(), ix.end() - (k - choose), ix.end());
    return z;
}
} // namespace eez::daily
