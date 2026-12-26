#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingOutputLeaders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingOutputLeaders.hpp.html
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
class ChangingOutputLeaders{
    using W=std::int64_t;std::vector<W> scores_;std::map<W,std::size_t> count_;
public:
    ChangingOutputLeaders(std::size_t n,W initial=0,bool static_baseline=false):scores_(n,initial){
        if(static_baseline && n==std::numeric_limits<std::size_t>::max())throw std::length_error("score count");
        if(n||static_baseline)count_[initial]=n+static_baseline;}
    std::optional<W> top()const{if(count_.empty())return std::nullopt;return count_.rbegin()->first;}
    bool change(std::size_t person,W delta){if(person>=scores_.size())throw std::out_of_range("person");W old=scores_[person];
        if((delta>0&&old>std::numeric_limits<W>::max()-delta)||(delta<0&&old<std::numeric_limits<W>::min()-delta))throw std::overflow_error("score");
        auto [before,bn]=*count_.rbegin();auto it=count_.find(old);if(!--it->second)count_.erase(it);W now=old+delta;++count_[now];scores_[person]=now;auto [after,an]=*count_.rbegin();
        bool a=old==before,b=now==after;return a!=b || (a&&b&&bn!=an);}
};
} // namespace eez::daily
