#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentDrawInversions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentDrawInversions.hpp.html
#include "detail/BagProbabilityRounding.hpp"
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t independent_draw_inversion_millionths(std::span<const unsigned> r){
    using namespace bag_probability_detail;using U=std::uint64_t;if(r.size()>1000)throw std::length_error("up to 1000 draws");
    std::array<U,101> freq{},coef{};for(auto b:r){if(!b||b>100)throw std::invalid_argument("upper bound 1..100");for(unsigned a=1;a<=100;++a)if(freq[a]){
        if(a<=b)coef[b]+=freq[a]*(a-1);else coef[a]+=freq[a]*(2*a-b-1);}
        ++freq[b];}
    Big den=integer(1),num;for(unsigned d=1;d<=100;++d)if(coef[d]){auto t=integer(2*d);num=num*t+den*integer(coef[d]);den=den*t;}
    auto n=U(r.size());return U(millionths(num,den,n?n*(n-1)/2:0));
}
} // namespace eez::daily
