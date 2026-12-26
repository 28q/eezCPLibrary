#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthPeriodicServiceStart.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NthPeriodicServiceStart.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PeriodicServiceStart{std::uint64_t time;std::size_t server;};
inline std::optional<PeriodicServiceStart> nth_periodic_service_start(std::span<const std::uint64_t> periods,std::uint64_t ordinal){
    using U=std::uint64_t;if(!ordinal)throw std::invalid_argument("positive ordinal");for(auto p:periods)if(!p)throw std::invalid_argument("positive period");if(periods.empty())return std::nullopt;
    auto reached=[&](U t){U left=ordinal;for(auto p:periods){U q=t/p;if(q>=left-1)return true;left-=q+1;}return false;};
    U lo=0,hi=std::numeric_limits<U>::max();if(!reached(hi))throw std::overflow_error("service time");while(lo<hi){U mid=lo+(hi-lo)/2;if(reached(mid))hi=mid;else lo=mid+1;}
    U rank=ordinal;if(lo)for(auto p:periods)rank-=1+(lo-1)/p;
    for(std::size_t i=0;i<periods.size();++i)if(lo%periods[i]==0&&!--rank)return PeriodicServiceStart{lo,i};
    throw std::logic_error("periodic rank lost");
}
} // namespace eez::daily
