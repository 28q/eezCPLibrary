#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuotientIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {

struct QuotientInterval {
    std::uint64_t first, last, quotient; // Closed interval.
};

template<class Visit>
void for_each_quotient_interval(std::uint64_t n, std::uint64_t first,
                                 std::uint64_t last, Visit visit, bool reverse=false) {
    using U=std::uint64_t;
    if (!first) throw std::invalid_argument("quotient intervals need positive denominators");
    if (first>last) return;
    if (reverse) {
        for (U r=last;;) {
            const U q=n/r;
            const U start = q == std::numeric_limits<U>::max() ? 1 : n/(q+1)+1;
            const U l=std::max(first,start);
            visit(QuotientInterval{l,r,q});
            if (l==first) break;
            r=l-1;
        }
    } else {
        for (U l=first;;) {
            const U q=n/l;
            const U r=q ? std::min(last,n/q) : last;
            visit(QuotientInterval{l,r,q});
            if (r==last) break;
            l=r+1;
        }
    }
}

} // namespace eez::daily
