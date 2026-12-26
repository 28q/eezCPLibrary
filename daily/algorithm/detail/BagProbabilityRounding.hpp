#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/BagProbabilityRounding.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/BagProbabilityRounding.hpp.html
#include "../../math/SignedDecimalInteger.hpp"
#include <cstdint>
#include <string>

namespace eez::daily::bag_probability_detail {
using Big=SignedDecimalInteger;
inline Big integer(std::uint64_t n){return Big(std::to_string(n));}
inline Big power(Big a,std::uint32_t exponent){auto r=integer(1);for(;exponent;exponent>>=1){if(exponent&1)r=r*a;if(exponent>1)a=a*a;}return r;}
// Positive denominator; the caller supplies an upper bound for the absolute integer part.
inline std::int64_t millionths(const Big& value,const Big& den,std::uint64_t bound){
    bool negative=value<Big{};auto scaled=(negative?-value:value)*integer(1000000);std::uint64_t lo=0,hi=bound*1000000;
    while(lo<hi){auto diff=hi-lo,mid=lo+diff/2+diff%2;if(den*integer(mid)<=scaled)lo=mid;else hi=mid-1;}
    auto twice=(scaled-den*integer(lo))*integer(2);if(twice>den||(twice==den&&(lo&1)))++lo;
    return negative?-std::int64_t(lo):std::int64_t(lo);
}
}
