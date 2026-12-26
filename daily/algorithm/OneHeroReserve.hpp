#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHeroReserve.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneHeroReserve.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class HeroReserveIndex {
    std::vector<std::uint32_t> a_;std::uint64_t total_=0;
public:
    explicit HeroReserveIndex(std::span<const std::uint32_t> strength):a_(strength.begin(),strength.end()){
        if(a_.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many people");
        std::sort(a_.begin(),a_.end());for(auto t:a_)total_+=t;
    }
    std::optional<std::uint64_t> minimum_training(std::uint32_t x,std::uint32_t y) const {
        if(a_.empty()||(a_.size()==1&&y))return std::nullopt;
        auto cost=[&](std::uint64_t t){const auto rest=total_-t;return (x>t?x-t:0)+(y>rest?y-rest:0);};
        auto it=std::lower_bound(a_.begin(),a_.end(),x);
        std::uint64_t best=std::numeric_limits<std::uint64_t>::max();
        if(it!=a_.end())best=cost(*it);
        if(it!=a_.begin())best=std::min(best,cost(*--it));
        return best;
    }
};
} // namespace eez::daily
