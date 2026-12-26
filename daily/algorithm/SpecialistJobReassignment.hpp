#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpecialistJobReassignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SpecialistJobReassignment.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t minimum_specialist_makespan(std::span<const std::uint32_t> own){
    if(own.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many workers");
    std::uint32_t lo=0,hi=0;for(auto x:own)hi=std::max(hi,x);
    while(lo<hi){
        auto t=lo+(hi-lo)/2;std::uint64_t need=0,give=0;
        for(auto x:own){if(x>t)need+=x-t;else give+=(t-x)/2;}
        if(give>=need)hi=t;else lo=t+1;
    }
    return lo;
}
} // namespace eez::daily
