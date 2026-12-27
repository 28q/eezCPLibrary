#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp.html
#include "detail/TransportPreorder.hpp"
#include <optional>

namespace eez::daily {
class OneStepLiftsToCommonRootRoute{
    std::vector<int> parent_;transport_detail::Tree tree_;transport_detail::Preorder preorder_;
public:
    explicit OneStepLiftsToCommonRootRoute(std::vector<int> p):parent_(std::move(p)),tree_(parent_),preorder_(tree_){}
    std::optional<int> endpoint(const std::vector<int>& stations) const{
        int last=tree_.root;for(int v:stations){transport_detail::check(v>=0 && v<tree_.n);int u=parent_[v]>=0?parent_[v]:v;if(tree_.depth[u]>tree_.depth[last])last=u;}
        for(int v:stations)if(!preorder_.contains(parent_[v]>=0?parent_[v]:v,last))return std::nullopt;
        return last;
    }
};
} // namespace eez::daily
