#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitBrewingLineStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitBrewingLineStarts.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct BrewingLinePlan {std::uint64_t finish;std::vector<std::uint64_t> starts;};
inline BrewingLinePlan no_wait_brewing_line_starts(const std::vector<std::uint32_t>& skill,const std::vector<std::uint32_t>& weight){
    using namespace transport_detail;check(weight.empty() || !skill.empty());std::vector<U> occupied(skill.size());BrewingLinePlan result{0,{}};
    for(U x:weight){U start=0,prefix=0;for(std::size_t i=0;i<skill.size();++i){if(occupied[i]>prefix)start=std::max(start,occupied[i]-prefix);prefix=add(prefix,x*skill[i]);}
        result.starts.push_back(start);U at=start;for(std::size_t i=0;i<skill.size();++i){at=add(at,x*skill[i]);occupied[i]=at;}result.finish=at;}
    return result;
}
} // namespace eez::daily
