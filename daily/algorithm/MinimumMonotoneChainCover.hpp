#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumMonotoneChainCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumMonotoneChainCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace eez::daily {

struct MonotoneChainCover {
    std::vector<std::vector<std::size_t>> chains;
    std::vector<std::size_t> obstruction;
};

template<class Sequence,class Compare=std::less<>>
MonotoneChainCover minimum_monotone_chain_cover(
    const Sequence& a,bool strict=false,Compare less={}) {
    MonotoneChainCover ans;
    std::vector<std::size_t> tail,prev(a.size(),a.size());
    const auto reverse_value=[&](auto x,auto y){return less(a[y],a[x]);};
    for(std::size_t i=0;i<a.size();++i){
        const auto at=strict?std::upper_bound(tail.begin(),tail.end(),i,reverse_value)
                            :std::lower_bound(tail.begin(),tail.end(),i,reverse_value);
        const auto p=std::size_t(at-tail.begin());
        if(p)prev[i]=tail[p-1];
        if(at==tail.end()){
            tail.push_back(i);
            ans.chains.push_back({i});
        }else{
            *at=i;ans.chains[p].push_back(i);
        }
    }
    if(!tail.empty())for(auto i=tail.back();i!=a.size();i=prev[i])ans.obstruction.push_back(i);
    std::reverse(ans.obstruction.begin(),ans.obstruction.end());
    return ans;
}

} // namespace eez::daily
