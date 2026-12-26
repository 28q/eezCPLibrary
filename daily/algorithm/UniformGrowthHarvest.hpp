#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformGrowthHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformGrowthHarvest.hpp.html
#include <algorithm>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <utility>

namespace eez::daily {
class UniformGrowthHarvest{
    using U=std::uint64_t;U growth_=0,count_=0;std::deque<std::pair<U,U>> batches_;
public:
    U size()const{return count_;}
    void grow(U delta){if(delta>std::numeric_limits<U>::max()-growth_)throw std::overflow_error("accumulated growth");growth_+=delta;}
    void plant(U count=1){
        if(!count)return;
        if(count>std::numeric_limits<U>::max()-count_)throw std::overflow_error("plant count");
        if(!batches_.empty() && batches_.back().first==growth_)batches_.back().second+=count;
        else batches_.emplace_back(growth_,count);
        count_+=count;
    }
    U harvest(U minimum_height){
        U removed=0;
        while(!batches_.empty() && growth_-batches_.front().first>=minimum_height){removed+=batches_.front().second;batches_.pop_front();}
        count_-=removed;return removed;
    }
};
} // namespace eez::daily
