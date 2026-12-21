#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinDistinctWeightPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MinDistinctWeightPartition.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DistinctWeightPartitionResult {
    std::int64_t cost;
    std::vector<std::size_t> cuts;
};

inline std::optional<DistinctWeightPartitionResult> min_distinct_weight_partition(
    std::span<const std::size_t> category,std::span<const std::int64_t> weight,
    std::size_t groups,std::size_t min_length=1,
    std::size_t max_length=std::numeric_limits<std::size_t>::max()) {
    using I=std::int64_t;
    const auto n=category.size();
    if (!min_length || min_length>max_length) throw std::invalid_argument("distinct partition length");
    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("distinct partition length");
    for (auto c:category) if(c>=weight.size()) throw std::out_of_range("partition category");
    for (auto w:weight) if(w<-1'000'000'000 || w>1'000'000'000)
        throw std::out_of_range("partition category weight");
    if(!groups)return n?std::nullopt:std::optional<DistinctWeightPartitionResult>{{0,{0}}};
    if(groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))
        return std::nullopt;
    std::vector<std::size_t> previous(n),last(weight.size(),0);
    for(std::size_t i=0;i<n;++i){
        auto c=category[i];previous[i]=last[c];last[c]=i+1;
    }

    using Best=std::optional<std::pair<I,std::size_t>>;
    const auto min=[](const Best& a,const Best& b)->Best{
        return a&&b?Best{std::min(*a,*b)}:a?a:b;
    };
    const auto apply=[](I add,Best a){if(a)a->first+=add;return a;};
    const auto combine=[](I a,I b){return a+b;};
    std::vector<std::optional<I>> old(n+1),next(n+1);
    std::vector<std::vector<std::size_t>> pred(groups,std::vector<std::size_t>(n+1));
    old[0]=0;
    for(std::size_t t=0;t<groups;++t){
        LazySegmentTree<Best,I,decltype(min),decltype(apply),decltype(combine)>
            tree(n,std::nullopt,min,apply,combine);
        for(std::size_t i=0;i<n;++i){
            const auto w=weight[category[i]];
            tree.apply(previous[i],i,w);
            if(old[i])tree.set(i,std::pair{*old[i]+w,i});
            next[i+1]=std::nullopt;
            const auto r=i+1;
            if(r<min_length)continue;
            const auto candidate=tree.fold(r>max_length?r-max_length:0,r-min_length+1);
            if(candidate){next[r]=candidate->first;pred[t][r]=candidate->second;}
        }
        old.swap(next);next[0]=std::nullopt;
    }
    if(!old.back())return std::nullopt;
    DistinctWeightPartitionResult ans{*old.back(),{n}};
    for(auto r=n,t=groups;t--;){
        r=pred[t][r];ans.cuts.push_back(r);
    }
    std::reverse(ans.cuts.begin(),ans.cuts.end());
    return ans;
}

} // namespace eez::daily
