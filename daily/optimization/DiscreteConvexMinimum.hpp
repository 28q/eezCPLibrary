#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DiscreteConvexMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/DiscreteConvexMinimum.hpp.html
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <type_traits>

namespace eez::daily {
template<class T>
struct DiscreteConvexMinimum {
    std::int64_t first,last;
    T value;
};

// f must be discrete convex on [lo,hi]: adjacent differences are nondecreasing.
// Only comparisons of f's values are used, not their differences.
template<class Eval>
auto discrete_convex_minimum(std::int64_t lo,std::int64_t hi,Eval&& f) {
    using I=std::int64_t;
    using T=std::remove_cvref_t<decltype(f(lo))>;
    if(lo>hi) throw std::invalid_argument("empty discrete convex interval");
    const auto search=[&](I l,I r,bool right) {
        while(l<r) {
            const auto m=std::midpoint(l,r);
            const auto a=f(m),b=f(m+1);
            const bool move_right=right?!(a<b):(b<a);
            if(move_right) l=m+1;
            else r=m;
        }
        return l;
    };
    const auto left=search(lo,hi,false),right=search(left,hi,true);
    return DiscreteConvexMinimum<T>{left,right,f(left)};
}
}  // namespace eez::daily
