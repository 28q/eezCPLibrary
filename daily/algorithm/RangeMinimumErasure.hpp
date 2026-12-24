#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinimumErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinimumErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct RangeMinimumErasureStep {std::size_t left,right;int value;};
// Choose a nonempty interval and set every occurrence of its CURRENT minimum
// to zero; zero is not ignored. Positions may remain positive in the target.
inline std::optional<std::vector<RangeMinimumErasureStep>> range_minimum_erasure(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    std::vector<RangeMinimumErasureStep> out;std::vector<std::size_t> stack;
    for(std::size_t i=0;i<p.size();++i){
        const int h=p[i];
        if(h<0 || (q[i]!=0 && q[i]!=h))return std::nullopt;
        while(!stack.empty() && out[stack.back()].value>h)stack.pop_back();
        const bool equal=!stack.empty() && out[stack.back()].value==h;
        if(q[i]==h){if(equal)stack.pop_back();continue;}
        if(equal)out[stack.back()].right=i+1;
        else{stack.push_back(out.size());out.push_back({i,i+1,h});}
    }
    std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){
        return a.value==b.value?a.left<b.left:a.value<b.value;});
    return out;
}
}  // namespace eez::daily
