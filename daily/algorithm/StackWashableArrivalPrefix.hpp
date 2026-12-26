#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackWashableArrivalPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StackWashableArrivalPrefix.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
inline int stack_washable_prefix(std::span<const std::int64_t>a){
    using namespace transport_detail;int n=size(a.size());std::vector<std::int64_t> sorted(a.begin(),a.end());std::sort(sorted.begin(),sorted.end());
    check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());std::vector<std::int64_t>bottom;
    std::vector<std::vector<std::int64_t>> piles;std::optional<std::int64_t> washed;
    for(int i=0;i<n;++i){auto x=a[i];if(washed&&x<*washed)return i;
        auto it=std::lower_bound(bottom.begin(),bottom.end(),x);std::size_t j=std::size_t(it-bottom.begin());
        if(j==bottom.size()){bottom.push_back(x);piles.emplace_back();}
        auto& p=piles[j];while(!p.empty()&&p.back()<x){washed=p.back();p.pop_back();}p.push_back(x);
    }return n;
}
} // namespace eez::daily
