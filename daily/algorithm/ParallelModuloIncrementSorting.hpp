#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelModuloIncrementSorting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelModuloIncrementSorting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct ModuloIncrementPlan {
    int rounds;
    std::vector<int> uses, result;
};
// In each round increment any subset of entries by 1 mod M. Make P nondecreasing.
inline std::optional<ModuloIncrementPlan> parallel_modulo_increment_sorting(std::span<const int> p,
                                                                            int mod) {
    if (mod <= 0)
        return std::nullopt;
    for (int x : p)
        if (x < 0 || x >= mod)
            return std::nullopt;
    auto check = [&](int k, std::vector<int> *out) {
        int prev = 0;
        for (int x : p) {
            const auto far = std::int64_t(x) + k;
            if (x <= prev) {
                if (far < prev)
                    return false;
            } else if (far < std::int64_t(mod) + prev)
                prev = x;
            if (out)
                out->push_back(prev);
        }
        return true;
    };
    int lo = 0, hi = mod - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid, nullptr))
            hi = mid;
        else
            lo = mid + 1;
    }
    ModuloIncrementPlan out{lo, {}, {}};
    check(lo, &out.result);
    for (std::size_t i = 0; i < p.size(); ++i) {
        const auto d = std::int64_t(out.result[i]) - p[i];
        out.uses.push_back(int(d < 0 ? d + mod : d));
    }
    return out;
}
} // namespace eez::daily
