#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MentorRatingCeilings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MentorRatingCeilings.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::size_t>> mentor_rating_ceilings(std::span<const std::uint32_t>a,std::uint32_t k=2){
    std::vector<std::pair<std::uint32_t,std::size_t>> ix;for(std::size_t i=0;i<a.size();++i)ix.emplace_back(a[i],i);std::sort(ix.begin(),ix.end());
    std::vector<std::optional<std::size_t>> out(a.size());for(std::size_t i=0;i<a.size();++i){auto cap=std::uint64_t(a[i])*k;auto it=std::upper_bound(ix.begin(),ix.end(),cap,[](auto v,auto p){return v<p.first;});
        if(it!=ix.begin()){--it;if(it->second!=i)out[i]=it->second;else if(it!=ix.begin())out[i]=std::prev(it)->second;}}return out;
}
} // namespace eez::daily
