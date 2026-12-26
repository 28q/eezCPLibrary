#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedShareGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedShareGroups.hpp.html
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
struct RankedSharePlan{std::int64_t score=0;std::vector<std::vector<std::size_t>> groups;};
inline RankedSharePlan ranked_share_groups(std::span<const std::int32_t> values,std::size_t s,std::size_t r){
    if(!r||r>s||values.size()%s||values.size()>std::numeric_limits<std::uint32_t>::max())throw std::invalid_argument("group size and rank");
    std::vector<std::size_t> p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});
    std::size_t n=values.size()/s,hi=0,lo=n*r;RankedSharePlan out;out.groups.resize(n);for(auto&g:out.groups){g.reserve(s);for(std::size_t i=0;i<r;++i)g.push_back(p[hi++]);out.score+=values[g.back()];for(std::size_t i=r;i<s;++i)g.push_back(p[lo++]);}return out;
}
} // namespace eez::daily
