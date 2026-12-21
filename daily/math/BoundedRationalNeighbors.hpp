#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedRationalNeighbors.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html

#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {

struct RationalFraction {
    std::uint64_t numerator,denominator;
    friend bool operator==(RationalFraction,RationalFraction)=default;
};
struct BoundedRationalNeighbors { RationalFraction lower,upper; };

// Floor and ceiling among positive reduced fractions with independent caps.
// A missing lower/upper neighbor is represented by 0/1 or 1/0 respectively.
inline BoundedRationalNeighbors bounded_rational_neighbors(
    std::uint64_t x,std::uint64_t y,std::uint64_t max_p,std::uint64_t max_q) {
    if(!x || !y || !max_p || !max_q)
        throw std::invalid_argument("positive target and bounds required");
    RationalFraction lower{0,1},upper{1,0};
    // Errors x*b-y*a and y*c-x*d for the current adjacent a/b and c/d.
    // Batched subtraction never increases either error or forms a cross product.
    auto left_error=x,right_error=y;
    while(lower.numerator<=max_p-upper.numerator &&
          lower.denominator<=max_q-upper.denominator) {
        const bool go_right=left_error>=right_error;
        auto& moving=go_right?lower:upper;
        const auto& fixed=go_right?upper:lower;
        auto& error=go_right?left_error:right_error;
        const auto other=go_right?right_error:left_error;
        auto k=error/other;
        if(fixed.numerator)
            k=std::min(k,(max_p-moving.numerator)/fixed.numerator);
        if(fixed.denominator)
            k=std::min(k,(max_q-moving.denominator)/fixed.denominator);
        moving.numerator+=k*fixed.numerator;
        moving.denominator+=k*fixed.denominator;
        error-=k*other;
        if(!error) return {moving,moving};
    }
    // Every fraction strictly between adjacent bounds has numerator and
    // denominator at least those of their mediant.
    return {lower,upper};
}

} // namespace eez::daily
