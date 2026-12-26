#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvertimeRoutePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OvertimeRoutePairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OvertimeRoutePlan{std::uint64_t excess=0;std::vector<std::size_t> evening_at_morning;};
inline OvertimeRoutePlan overtime_route_pairs(std::span<const std::uint32_t>a,std::span<const std::uint32_t>b,std::uint64_t d){
    if(a.size()!=b.size())throw std::invalid_argument("equal shift counts");
    std::vector<std::size_t>x(a.size()),y(b.size());std::iota(x.begin(),x.end(),std::size_t(0));std::iota(y.begin(),y.end(),std::size_t(0));std::sort(x.begin(),x.end(),[&](auto i,auto j){return a[i]<a[j];});std::sort(y.begin(),y.end(),[&](auto i,auto j){return b[i]>b[j];});
    OvertimeRoutePlan v{0,std::vector<std::size_t>(a.size())};for(std::size_t k=0;k<x.size();++k){auto i=x[k],j=y[k];v.evening_at_morning[i]=j;auto s=std::uint64_t(a[i])+b[j];if(s>d){if(s-d>std::numeric_limits<std::uint64_t>::max()-v.excess)throw std::overflow_error("total overtime");v.excess+=s-d;}}return v;
}
} // namespace eez::daily
