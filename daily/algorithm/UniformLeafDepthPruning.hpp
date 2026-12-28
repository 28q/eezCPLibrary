#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLeafDepthPruning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLeafDepthPruning.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct UniformLeafDepthPruning {
    struct Result {int removed,depth;};
    static Result minimum(const std::vector<int>& parent) {
        using namespace transport_detail;Tree t(parent);auto hi=t.depth;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it) if(parent[*it]>=0)
            hi[parent[*it]]=std::max(hi[parent[*it]],hi[*it]);
        std::vector<int> delta(std::size_t(t.n)+1);
        for(int v=0;v<t.n;++v){++delta[t.depth[v]];--delta[std::size_t(hi[v])+1];}
        int kept=0,best=0,depth=0;for(int d=0;d<t.n;++d){kept+=delta[d];if(kept>best){best=kept;depth=d;}}
        return {t.n-best,depth};
    }
};
} // namespace eez::daily
