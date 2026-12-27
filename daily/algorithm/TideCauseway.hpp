#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TideCauseway.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TideCauseway.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// Tide phase goes -k,-k+1,...,k-1, then wraps. Height is the absolute signed phase.
inline bool tide_causeway(std::span<const int> depth, int k, int limit) {
    using namespace transport_detail;
    check(k >= 0 && limit >= 0);
    std::int64_t phase = -std::int64_t(k);
    bool possible = true;
    for (int d : depth) {
        check(d >= 0);
        std::int64_t room = std::int64_t(limit) - d;
        if (room < 0)
            possible = false;
        else if (room >= k)
            phase = -std::int64_t(k);
        else {
            phase = std::max(-room, phase + 1);
            if (phase > room)
                possible = false;
        }
    }
    return possible;
}
} // namespace eez::daily
