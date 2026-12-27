#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricTeachingPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTeachingPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t asymmetric_teaching_pairs(std::vector<std::vector<std::uint32_t>> profiles){
    if(profiles.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("people");
    std::map<std::vector<std::uint32_t>,std::size_t> freq;for(auto&v:profiles){if(v.size()>8)throw std::length_error("at most eight listed skills");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());++freq[v];}
    std::uint64_t total=0;for(auto const&v:profiles){auto can=profiles.size();std::vector<std::uint32_t> sub;for(unsigned m=0;m<(1u<<v.size());++m){sub.clear();for(unsigned i=0;i<v.size();++i)if(m>>i&1)sub.push_back(v[i]);auto it=freq.find(sub);if(it!=freq.end())can-=it->second;}total+=can;}return total;
}
} // namespace eez::daily
