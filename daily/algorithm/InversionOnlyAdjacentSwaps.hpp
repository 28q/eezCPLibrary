#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionOnlyAdjacentSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionOnlyAdjacentSwaps.hpp.html
#include "FixedStrideSwapPlan.hpp"
#include "InversionCount.hpp"
#include <cstddef>
#include <functional>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class InversionSwapStatus { reachable, different_length, incompatible_stable_class, blocked_crossing };

struct InversionSwapCrossing {
    std::size_t source_left, source_right;
    std::size_t target_of_left, target_of_right;
};

struct InversionOnlySwapResult {
    InversionSwapStatus status;
    std::optional<FixedStrideSwapPlan> plan; // stride 1, fewest unit operations
    std::optional<std::size_t> mismatch_target; // first unmatched target occurrence
    std::optional<InversionSwapCrossing> crossing;
};

// Swap adjacent (x,y) only if less(y,x). The target must match by value
// equality, not just by comparator-equivalence.
template<class Seq,class Compare=std::less<>>
InversionOnlySwapResult inversion_only_adjacent_swaps(const Seq& p,const Seq& q,Compare less={}) {
    using S=std::size_t;
    using Status=InversionSwapStatus;
    const S n=p.size();
    if(n!=q.size())return {Status::different_length,{},{},{}};
    std::map<typename Seq::value_type,std::vector<S>,Compare> source(less);
    for(S i=n;i>0;--i)source[p[i-1]].push_back(i-1);
    std::vector<S> order(n),target(n),identity(n);
    for(S i=0;i<n;++i){
        auto it=source.find(q[i]);
        if(it==source.end() || it->second.empty() || !(p[it->second.back()]==q[i]))
            return {Status::incompatible_stable_class,{},i,{}};
        const S j=it->second.back();it->second.pop_back();order[i]=j;target[j]=i;
    }
    std::iota(identity.begin(),identity.end(),S{0});
    auto plan=FixedStrideSwapPlan::build(identity,order,1);
    if(!plan)throw std::logic_error("invalid occurrence matching");
    if(plan->count()!=0) {
        const auto a=inversion_count(p,less), b=inversion_count(q,less);
        if(a<b || a-b!=plan->count()) {
            // Of already-scanned source positions whose token finishes to the
            // RIGHT of this one, find the minimum by key. It must be strictly
            // greater than this key, or that forced crossing is forbidden.
            std::vector<S> best(n+1,n);
            auto min_id=[&](S x,S y){return x==n?y:y==n?x:less(p[y],p[x])?y:x;};
            for(S i=0;i<n;++i) {
                const S r=n-target[i]; S j=n;
                for(S k=r-1;k;k&=k-1)j=min_id(j,best[k]);
                if(j<n && !less(p[i],p[j]))
                    return {Status::blocked_crossing,{},{},InversionSwapCrossing{j,i,target[j],target[i]}};
                for(S k=r;;){
                    best[k]=min_id(best[k],i);
                    const S step=k&(S{0}-k);if(step>n-k)break;k+=step;
                }
            }
            throw std::logic_error("inconsistent comparison or equality");
        }
    }
    return {Status::reachable,std::move(plan),{},{}};
}

} // namespace eez::daily
