#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathReorientation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathReorientation.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
// Bit at a nonroot vertex: 1 = child -> parent, 0 = parent -> child.
inline std::vector<std::vector<int>> tree_path_reorient(std::span<const int> parent,
        std::span<const int> before,std::span<const int> after) {
    using namespace transport_detail;
    Tree t(parent);check(before.size()==parent.size() && after.size()==parent.size());
    bits(before);bits(after);
    std::vector<std::vector<int>> in(t.n),out(t.n),ans;
    std::vector<int> dest(t.n),next(t.n,-1),start(t.n,-1);
    for(int i=0;i<t.n;++i) if(i!=t.root && before[i]!=after[i]) {
        const int x=before[i]?i:parent[i], y=before[i]?parent[i]:i;
        in[y].push_back(i);out[x].push_back(i);dest[i]=y;
    }
    for(int v=0;v<t.n;++v) {
        auto len=std::min(in[v].size(),out[v].size());
        for(std::size_t i=0;i<len;++i)next[in[v][i]]=out[v][i];
        for(std::size_t i=len;i<out[v].size();++i)start[out[v][i]]=v;
    }
    for(int i=0;i<t.n;++i)if(start[i]!=-1) {
        auto& row=ans.emplace_back();row.push_back(start[i]);
        for(int e=i;e!=-1;e=next[e])row.push_back(dest[e]);
    }
    return ans;
}
}
