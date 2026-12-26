#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoChoicePrioritySuffix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoChoicePrioritySuffix.hpp.html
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
inline std::vector<std::size_t> two_choice_priority_suffix(std::size_t item_count,std::span<const std::pair<std::size_t,std::size_t>> preferences){
    auto n=preferences.size();for(auto [a,b]:preferences)if(a>=item_count||b>=item_count)throw std::out_of_range("preference");std::vector<std::size_t> held(item_count,n),out(n);std::size_t recipients=0;
    for(std::size_t i=n;i--;){auto j=i,item=preferences[i].first;for(;;){auto old=held[item];if(old<j)break;held[item]=j;
            if(old==n){++recipients;break;}if(item==preferences[old].second)break;j=old;item=preferences[old].second;}out[i]=recipients;}
    return out;
}
} // namespace eez::daily
