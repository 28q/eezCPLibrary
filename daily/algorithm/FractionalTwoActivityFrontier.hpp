#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FractionalTwoActivityFrontier.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FractionalTwoActivityFrontier.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class FractionalTwoActivityFrontier{
    using U=std::uint64_t;using P=std::pair<std::uint32_t,std::uint32_t>;std::vector<P> slots_;std::vector<U> cap_{0},lost_{0};U total_=0;
public:
    explicit FractionalTwoActivityFrontier(std::span<const P> slots){if(slots.size()>1000000)throw std::length_error("slot count");for(auto [c,e]:slots){if(c>1000000||e>1000000)throw std::out_of_range("slot output");total_+=e;if(c)slots_.emplace_back(c,e);}
        std::sort(slots_.begin(),slots_.end(),[](P a,P b){return U(a.second)*b.first<U(b.second)*a.first;});for(auto [c,e]:slots_){cap_.push_back(cap_.back()+c);lost_.push_back(lost_.back()+e);}}
    bool feasible(U c,U e)const{if(e>total_||c>cap_.back())return false;if(!c)return true;
        auto j=std::size_t(std::lower_bound(cap_.begin(),cap_.end(),c)-cap_.begin())-1;auto left=total_-lost_[j];if(left<e)return false;return (c-cap_[j])*slots_[j].second<=(left-e)*slots_[j].first;}
};
} // namespace eez::daily
