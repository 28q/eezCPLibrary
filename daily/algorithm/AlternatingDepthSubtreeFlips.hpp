#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDepthSubtreeFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeFlips.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
inline std::vector<int> alternating_depth_subtree_flips(const std::vector<int>& p,const std::vector<int>& initial,const std::vector<int>& target){
    using namespace transport_detail;Tree t(p);check(p.size()==initial.size() && p.size()==target.size());bits(initial);bits(target);
    std::vector<std::array<int,2>> changed(t.n);std::vector<int> ops;
    for(int v:t.order){if(v!=t.root)changed[v]=changed[p[v]];int k=t.depth[v]%2;
        if((initial[v]^changed[v][k])!=target[v]){changed[v][k]^=1;ops.push_back(v);}}
    return ops;
}
} // namespace eez::daily
