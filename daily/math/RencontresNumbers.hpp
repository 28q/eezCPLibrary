#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RencontresNumbers.hpp
// https://28q.github.io/eezCPLibrary/daily/math/RencontresNumbers.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// T only needs addition, multiplication and a constructor from size_t.
template<class T>
std::vector<T> derangement_numbers(std::size_t n) {
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("derangement table too large");
    std::vector<T> d(n + 1, T{0});
    d[0] = T{1};
    for (std::size_t i = 2; i <= n; ++i)
        d[i] = static_cast<T>(i - 1) * (d[i - 1] + d[i - 2]);
    return d;
}

// Pascal update in one row; works without factorial division over arbitrary rings.
template<class T>
std::vector<T> rencontres_numbers(std::size_t n) {
    const auto d = derangement_numbers<T>(n);
    std::vector<T> ans(n + 1, T{0});
    ans[0] = T{1};
    for (std::size_t i = 1; i <= n; ++i)
        for (auto j = i; j != 0; --j) ans[j] = ans[j] + ans[j - 1];
    for (std::size_t k = 0; k <= n; ++k) ans[k] = ans[k] * d[n - k];
    return ans;
}
}  // namespace eez::daily
