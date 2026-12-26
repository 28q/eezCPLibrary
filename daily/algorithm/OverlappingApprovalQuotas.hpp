#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingApprovalQuotas.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingApprovalQuotas.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ApprovalItem { std::uint32_t cost; bool first,second; };
inline std::optional<std::uint64_t> minimum_approval_quota_cost(std::span<const ApprovalItem> items, std::uint32_t a, std::uint32_t b) {
    if (items.size()>=std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many candidates");
    std::vector<std::uint64_t> f{0},s{0},both{0};
    for(auto [c,x,y]:items) if(x||y) (x&&y?both:x?f:s).push_back(c);
    for(auto* v:{&f,&s,&both}){
        std::sort(v->begin()+1,v->end());
        for(std::size_t i=1;i<v->size();++i) (*v)[i]+=(*v)[i-1];
    }
    std::optional<std::uint64_t> ans;
    for(std::size_t x=0;x<both.size();++x){
        const std::size_t i=x<a?a-x:0,j=x<b?b-x:0;
        if(i>=f.size()||j>=s.size()) continue;
        auto sum=both[x]+f[i]+s[j];
        if(!ans||sum<*ans) ans=sum;
    }
    return ans;
}
} // namespace eez::daily
