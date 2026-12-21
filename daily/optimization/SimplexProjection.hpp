#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexProjection.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexProjection.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace simplex_projection_detail {

using R=long double;
using V=std::vector<R>;

inline void validate(std::span<const R> y,R mass) {
    if (!std::isfinite(mass)||mass<0||
        !std::all_of(y.begin(),y.end(),[](R x){return std::isfinite(x);}))
        throw std::invalid_argument("invalid projection input");
}

inline V project(std::span<const R> y,R mass) {
    V out(y.size());
    if (!mass) return out;
    if (y.empty()) throw std::invalid_argument("positive mass needs a coordinate");
    V sorted(y.begin(),y.end());
    std::sort(sorted.begin(),sorted.end(),std::greater<R>{});
    R remaining=mass;
    std::size_t active=1;
    while (active<sorted.size()) {
        const R gap=sorted[active-1]-sorted[active],width=static_cast<R>(active);
        if (gap!=0) {
            if (!(gap<remaining/width)) break;
            remaining=std::max(0.L,std::fma(-width,gap,remaining));
        }
        ++active;
    }
    // Use a local origin instead of subtracting a global Lagrange multiplier,
    // which can round to the input's large shared offset.
    const R pivot=sorted[active-1],level=remaining/static_cast<R>(active);
    for (std::size_t i=0;i<y.size();++i) {
        if (y[i]>=pivot) out[i]=std::min(mass,(y[i]-pivot)+level);
    }
    return out;
}

} // namespace simplex_projection_detail

// Euclidean projection onto {x_i >= 0, sum x_i = mass}.
inline std::vector<long double> simplex_projection(std::span<const long double> y,long double mass=1) {
    simplex_projection_detail::validate(y,mass);
    return simplex_projection_detail::project(y,mass);
}

// Euclidean projection onto {sum |x_i| <= radius}.
inline std::vector<long double> l1_ball_projection(std::span<const long double> y,long double radius=1) {
    simplex_projection_detail::validate(y,radius);
    std::vector<long double> z(y.size());
    auto remaining=radius;
    bool inside=true;
    for (std::size_t i=0;i<y.size();++i) {
        z[i]=std::abs(y[i]);
        if (z[i]>remaining) inside=false;
        else remaining-=z[i];
    }
    if (inside) return {y.begin(),y.end()};
    auto out=simplex_projection_detail::project(z,radius);
    for (std::size_t i=0;i<y.size();++i) out[i]=std::copysign(out[i],y[i]);
    return out;
}

} // namespace eez::daily
