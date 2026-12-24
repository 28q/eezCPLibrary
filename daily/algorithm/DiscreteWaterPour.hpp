#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscreteWaterPour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscreteWaterPour.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <iterator>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// A droplet seeks downhill first to the left, then right; among equal minima it
// stops at the nearest cell in the chosen direction, or the source if no drop.
inline std::optional<std::vector<std::int64_t>> discrete_water_pour(
        std::span<const int> p,std::size_t source,std::size_t volume,std::size_t budget=2'000'000){
    if(source>=p.size())return std::nullopt;
    if(volume>budget || volume>std::size_t(std::numeric_limits<std::int64_t>::max()-std::numeric_limits<int>::max()))
        throw std::length_error("water event budget");
    std::vector<std::int64_t> h(p.begin(),p.end());std::set<std::size_t> up,down;
    auto update=[&](std::size_t i){
        if(i+1==h.size())return;
        up.erase(i);down.erase(i);if(h[i]<h[i+1])up.insert(i);if(h[i]>h[i+1])down.insert(i);
    };
    for(std::size_t i=0;i<h.size();++i)update(i);
    for(std::size_t t=0;t<volume;++t){
        auto a=down.lower_bound(source);const auto l=(a==down.begin()?0:*std::prev(a)+1);
        auto x=up.lower_bound(l);auto place=source;
        if(x!=up.end() && *x<source)place=*x;
        else{
            x=up.lower_bound(source);const auto r=(x==up.end()?h.size()-1:*x);a=down.lower_bound(r);
            if(a!=down.begin() && *std::prev(a)>=source)place=*std::prev(a)+1;
        }
        ++h[place];if(place)update(place-1);update(place);
    }return h;
}
}  // namespace eez::daily
