#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentBoxClip.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentBoxClip.hpp.html
#include "IntegerGeometry.hpp"
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {

struct AxisBox { IntPoint lo, hi; };
enum class LinearDomain { line, ray, segment };
struct ClipParameter {
    std::int64_t numerator, denominator; // denominator > 0
    friend constexpr bool operator<(ClipParameter a, ClipParameter b) {
        return a.numerator * b.denominator < b.numerator * a.denominator;
    }
};
struct BoxClipInterval {
    std::optional<ClipParameter> lo, hi; // Missing bound means infinity.
};

inline std::optional<BoxClipInterval> clip_to_box(IntPoint a, IntPoint b, AxisBox box,
                                                 LinearDomain domain = LinearDomain::segment) {
    if (box.lo.x > box.hi.x || box.lo.y > box.hi.y) throw std::invalid_argument("inverted axis box");
    BoxClipInterval out;
    if (domain != LinearDomain::line) out.lo = ClipParameter{0,1};
    if (domain == LinearDomain::segment) out.hi = ClipParameter{1,1};
    auto axis = [&](std::int64_t p, std::int64_t q, std::int64_t l, std::int64_t r) {
        const auto d = q - p;
        if (d == 0) return l <= p && p <= r;
        auto lo = d > 0 ? ClipParameter{l-p,d} : ClipParameter{p-r,-d};
        auto hi = d > 0 ? ClipParameter{r-p,d} : ClipParameter{p-l,-d};
        if (!out.lo || *out.lo < lo) out.lo = lo;
        if (!out.hi || hi < *out.hi) out.hi = hi;
        return !(*out.hi < *out.lo);
    };
    if (!axis(a.x,b.x,box.lo.x,box.hi.x) || !axis(a.y,b.y,box.lo.y,box.hi.y)) return std::nullopt;
    return out;
}

} // namespace eez::daily
