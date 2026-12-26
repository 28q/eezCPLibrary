#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointEqualSumBarter.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointEqualSumBarter.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::array<std::size_t,4>> equal_sum_barter(std::span<const std::int32_t> values){
    using A=std::array<std::size_t,4>;std::map<std::int32_t,std::vector<std::size_t>> ids;std::optional<std::pair<std::size_t,std::size_t>> duplicate;
    for(std::size_t i=0;i<values.size();++i){auto& v=ids[values[i]];v.push_back(i);if(v.size()==4)return A{v[0],v[1],v[2],v[3]};
        if(v.size()==2){if(duplicate)return A{v[0],duplicate->first,v[1],duplicate->second};duplicate=std::pair{v[0],v[1]};}}
    std::map<std::int64_t,std::pair<std::size_t,std::size_t>> seen;
    if(duplicate){auto [a,b]=*duplicate;seen.emplace(std::int64_t(values[a])+values[b],*duplicate);}
    for(auto it=ids.begin();it!=ids.end();++it)for(auto jt=ids.begin();jt!=it;++jt){
        auto i=it->second.front(),j=jt->second.front();auto [p,added]=seen.emplace(std::int64_t(values[i])+values[j],std::pair{i,j});
        if(!added)return A{p->second.first,p->second.second,i,j};}
    return std::nullopt;
}
} // namespace eez::daily
