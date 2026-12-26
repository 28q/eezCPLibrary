#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepresentativeValueRange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepresentativeValueRange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {
struct RepresentativeValueRange{std::int32_t low,high;std::vector<std::size_t> index;};
inline std::optional<RepresentativeValueRange> representative_range(const std::vector<std::vector<std::int32_t>>& bags){
    if(bags.empty())return std::nullopt;
    using Item=std::pair<std::int32_t,std::size_t>;std::vector<Item> a;
    for(std::size_t i=0;i<bags.size();++i){if(bags[i].empty())return std::nullopt;for(auto v:bags[i])a.emplace_back(v,i);}
    std::sort(a.begin(),a.end());std::size_t covered=0,l=0;std::vector<std::size_t> cnt(bags.size());
    RepresentativeValueRange best{a.front().first,a.back().first,{}};
    for(const auto& [high,g]:a){
        if(!cnt[g]++)++covered;
        while(covered==bags.size()){
            auto [low,j]=a[l++];auto width=std::int64_t(high)-low;
            if(width<std::int64_t(best.high)-best.low){best.low=low;best.high=high;}
            if(!--cnt[j])--covered;
        }
    }
    for(const auto& bag:bags){auto it=std::find_if(bag.begin(),bag.end(),[&](auto v){return best.low<=v && v<=best.high;});best.index.push_back(it-bag.begin());}
    return best;
}
} // namespace eez::daily
