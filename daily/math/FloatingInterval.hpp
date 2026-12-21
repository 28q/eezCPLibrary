#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FloatingInterval.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FloatingInterval.hpp.html
#include <algorithm>
#include <cmath>
#include <concepts>
#include <limits>
#include <optional>
#include <stdexcept>

namespace eez::daily {

// Closed enclosure of finite reals; either endpoint may be unbounded.
template<std::floating_point F=double>
class FloatingInterval {
    static_assert(std::numeric_limits<F>::is_iec559);
    static constexpr F inf=std::numeric_limits<F>::infinity();
    F lo_,hi_;

    static F down(F x) { return std::nextafter(x,-inf); }
    static F up(F x) { return std::nextafter(x,inf); }
    static F extended_product(F x,F y) { return x==0||y==0?F{0}:x*y; }

public:
    explicit FloatingInterval(F point):FloatingInterval(point,point) {}

    FloatingInterval(F lo,F hi):lo_(lo),hi_(hi) {
        if (!(lo<=hi)||lo==inf||hi==-inf) throw std::invalid_argument("invalid floating interval");
    }

    static FloatingInterval entire() { return {-inf,inf}; }
    F lower() const noexcept { return lo_; }
    F upper() const noexcept { return hi_; }
    bool contains(F x) const noexcept { return std::isfinite(x)&&lo_<=x&&x<=hi_; }

    friend FloatingInterval hull(FloatingInterval a,FloatingInterval b) {
        return {std::min(a.lo_,b.lo_),std::max(a.hi_,b.hi_)};
    }
    friend std::optional<FloatingInterval> intersection(FloatingInterval a,FloatingInterval b) {
        const F lo=std::max(a.lo_,b.lo_),hi=std::min(a.hi_,b.hi_);
        if (lo>hi) return std::nullopt;
        return FloatingInterval(lo,hi);
    }

    FloatingInterval operator-() const { return {-hi_,-lo_}; }

    friend FloatingInterval operator+(FloatingInterval a,FloatingInterval b) {
        return {down(a.lo_+b.lo_),up(a.hi_+b.hi_)};
    }
    friend FloatingInterval operator-(FloatingInterval a,FloatingInterval b) {
        return {down(a.lo_-b.hi_),up(a.hi_-b.lo_)};
    }
    friend FloatingInterval operator*(FloatingInterval a,FloatingInterval b) {
        if ((a.lo_==0&&a.hi_==0)||(b.lo_==0&&b.hi_==0)) return FloatingInterval(F{0});
        const auto [lo,hi]=std::minmax({extended_product(a.lo_,b.lo_),extended_product(a.lo_,b.hi_),
                                        extended_product(a.hi_,b.lo_),extended_product(a.hi_,b.hi_)});
        const bool nonnegative=(a.lo_>=0&&b.lo_>=0)||(a.hi_<=0&&b.hi_<=0);
        const bool nonpositive=(a.lo_>=0&&b.hi_<=0)||(a.hi_<=0&&b.lo_>=0);
        return {nonnegative?std::max(F{0},down(lo)):down(lo),
                nonpositive?std::min(F{0},up(hi)):up(hi)};
    }

    FloatingInterval reciprocal() const {
        if (contains(F{0})) throw std::domain_error("interval reciprocal includes zero");
        return {hi_==inf?F{0}:down(F{1}/hi_),lo_==-inf?F{0}:up(F{1}/lo_)};
    }
    friend FloatingInterval operator/(FloatingInterval a,FloatingInterval b) {
        return a*b.reciprocal();
    }

    FloatingInterval square() const {
        const F a=std::abs(lo_),b=std::abs(hi_);
        const F near=std::min(a,b),far=std::max(a,b);
        if (far==0) return FloatingInterval(F{0});
        return {contains(F{0})?F{0}:std::max(F{0},down(near*near)),up(far*far)};
    }

    FloatingInterval square_root() const {
        if (lo_<0) throw std::domain_error("interval square root includes negative values");
        if (hi_==0) return FloatingInterval(F{0});
        return {lo_==0?F{0}:std::max(F{0},down(std::sqrt(lo_))),up(std::sqrt(hi_))};
    }
};

} // namespace eez::daily
