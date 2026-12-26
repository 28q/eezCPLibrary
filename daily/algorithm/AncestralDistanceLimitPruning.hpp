#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AncestralDistanceLimitPruning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AncestralDistanceLimitPruning.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<int> ancestral_distance_limit_pruning(const std::vector<int>&parent,const std::vector<std::int32_t>&edge_to_parent,
    const std::vector<std::uint32_t>&limit){
    using namespace transport_detail;check(parent.size()==edge_to_parent.size()&&parent.size()==limit.size());if(parent.empty())return {};
    Tree t(parent);std::vector<std::int64_t>excess(t.n);std::vector<bool>drop(t.n);for(int v:t.order)if(parent[v]>=0){
        int p=parent[v];excess[v]=std::max<std::int64_t>(0,excess[p]+edge_to_parent[v]);drop[v]=drop[p]||excess[v]>limit[v];}
    std::vector<int>r;for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(drop[*it])r.push_back(*it);return r;
}
} // namespace eez::daily
