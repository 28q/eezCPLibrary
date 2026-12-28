#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> bounded_multiplicity_mean_spectrum(unsigned n, unsigned k,
                                                                     std::uint32_t mod) {
    using U = std::uint64_t;
    if (n > 100 || k > 100 || !mod)
        throw std::out_of_range("bounded mean domain");
    std::vector<std::vector<std::uint32_t>> p(n);
    if (!n)
        return {};
    p[0] = {1 % mod};
    for (unsigned d = 1; d < n; ++d) {
        const auto &prev = p[d - 1];
        auto &cur = p[d];
        cur.resize(prev.size() + d * k);
        for (unsigned s = 0; s < cur.size(); ++s) {
            U v = s < prev.size() ? prev[s] : 0;
            if (s >= d)
                v += cur[s - d];
            auto span = d * (k + 1);
            if (s >= span && s - span < prev.size())
                v += mod - prev[s - span];
            cur[s] = static_cast<std::uint32_t>(v % mod);
        }
    }
    std::vector<std::uint32_t> z(n);
    for (unsigned i = 0; i < n; ++i) {
        auto &a = p[i];
        auto &b = p[n - 1 - i];
        U sum = 0;
        for (unsigned t = 0; t < std::min(a.size(), b.size()); ++t)
            sum = (sum + U(a[t]) * b[t]) % mod;
        z[i] = static_cast<std::uint32_t>((sum * (k + 1) + mod - 1) % mod);
    }
    return z;
}
} // namespace eez::daily
