#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalTripleExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalTripleExtrema.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ReciprocalTripleFraction {
    std::int64_t numerator, denominator;
    std::array<std::size_t, 3> indices;
};
inline std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>>
reciprocal_triple_extrema(std::span<const std::int32_t> a) {
    using L = std::int64_t;
    using U = std::uint64_t;
    for (auto x : a)
        if (!x || x < -1000000 || x > 1000000)
            throw std::invalid_argument("nonzero and |x|<=1e6");
    if (a.size() < 3)
        return std::nullopt;
    std::vector<std::size_t> ix(a.size());
    std::iota(ix.begin(), ix.end(), std::size_t(0));
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) {
        auto x = a[i], y = a[j];
        if ((x < 0) != (y < 0))
            return x < 0;
        return x > y;
    });
    if (ix.size() > 6) {
        std::copy(ix.end() - 3, ix.end(), ix.begin() + 3);
        ix.resize(6);
    }
    auto cmp = [](U n, U d, U m, U e) {
        bool rev = false;
        for (;;) {
            auto q = n / d, v = m / e;
            if (q != v)
                return (q < v) != rev;
            n %= d;
            m %= e;
            if (!n || !m)
                return n == m ? false : (n == 0) != rev;
            std::swap(n, d);
            std::swap(m, e);
            rev = !rev;
        }
    };
    auto less = [&](auto const &x, auto const &y) {
        if ((x.numerator < 0) != (y.numerator < 0))
            return x.numerator < 0;
        if (x.numerator < 0)
            return cmp(-y.numerator, y.denominator, -x.numerator, x.denominator);
        return cmp(x.numerator, x.denominator, y.numerator, y.denominator);
    };
    std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>> z;
    for (std::size_t i = 0; i < ix.size(); ++i)
        for (std::size_t j = 0; j < i; ++j)
            for (std::size_t k = 0; k < j; ++k) {
                L x = a[ix[i]], y = a[ix[j]], w = a[ix[k]], n = x + y + w, d = x * y * w;
                if (d < 0) {
                    n = -n;
                    d = -d;
                }
                auto g = std::gcd(n, d);
                ReciprocalTripleFraction f{n / g, d / g, {ix[k], ix[j], ix[i]}};
                if (!z)
                    z = std::pair{f, f};
                else {
                    if (less(f, z->first))
                        z->first = f;
                    if (less(z->second, f))
                        z->second = f;
                }
            }
    return z;
}
} // namespace eez::daily
