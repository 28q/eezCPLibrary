#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardColorPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardColorPairs.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::size_t,std::size_t>> wildcard_color_pairs(std::span<const std::optional<std::uint32_t>> left,std::span<const std::optional<std::uint32_t>> right){
    using V=std::vector<std::size_t>;V wild_l,wild_r,extra_l,extra_r;
    std::map<std::uint32_t,V> by_color;
    for(std::size_t i=0;i<left.size();++i)if(left[i])by_color[*left[i]].push_back(i);else wild_l.push_back(i);
    std::vector<std::pair<std::size_t,std::size_t>> pairs;
    for(std::size_t j=0;j<right.size();++j){
        if(!right[j]){wild_r.push_back(j);continue;}
        auto it=by_color.find(*right[j]);
        if(it!=by_color.end()&&!it->second.empty()){pairs.emplace_back(it->second.back(),j);it->second.pop_back();}
        else extra_r.push_back(j);
    }
    for(auto& entry:by_color)extra_l.insert(extra_l.end(),entry.second.begin(),entry.second.end());
    auto take=[&](V& x,V& y){while(!x.empty()&&!y.empty()){pairs.emplace_back(x.back(),y.back());x.pop_back();y.pop_back();}};
    take(wild_l,extra_r);take(extra_l,wild_r);take(wild_l,wild_r);return pairs;
}
} // namespace eez::daily
