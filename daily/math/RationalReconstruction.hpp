#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RationalReconstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/math/RationalReconstruction.hpp.html
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>

namespace eez::daily {

struct ReconstructedFraction {
    std::int64_t numerator;
    std::uint64_t denominator;
};

// Unique reduced a/b with |a|<=A, 1<=b<=B and a == residue*b (mod m).
// Requires 2*A*B < m, and 1<=m<=INT64_MAX.
inline std::optional<ReconstructedFraction> reconstruct_rational(
    std::uint64_t residue, std::uint64_t m, std::uint64_t A, std::uint64_t B) {
    using U = std::uint64_t;
    using I = std::int64_t;
    if (!m || m > U(INT64_MAX) || !B || A > (m-1)/2/B)
        throw std::invalid_argument("rational reconstruction requires 2*A*B < m");
    U old=m, r=residue%m;
    I previous=0, t=1;
    while (r>A) {
        const U q=old/r;
        const U remainder=old%r;
        // Coefficients alternate signs and their magnitudes grow to at most m.
        const I next=previous-I(q)*t;
        old=r; r=remainder;
        previous=t; t=next;
    }
    const U b=t<0 ? U(-t) : U(t);
    if (!b || b>B || std::gcd(r,b)!=1) return std::nullopt;
    return ReconstructedFraction{t<0 ? -I(r) : I(r), b};
}

} // namespace eez::daily
