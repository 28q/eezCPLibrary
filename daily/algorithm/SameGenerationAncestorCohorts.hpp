#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameGenerationAncestorCohorts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameGenerationAncestorCohorts.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
class SameGenerationAncestorCohorts {
    transport_detail::RootIndex idx;std::vector<std::vector<int>> by_depth;
    static std::vector<int> augment(std::span<const int> p){using namespace transport_detail;int n=size(p.size());
        check(n<std::numeric_limits<int>::max());std::vector<int> a(p.begin(),p.end());
        for(int &x:a){check(x>=-1&&x<n);if(x==-1)x=n;}a.push_back(-1);return a;}
public:
    explicit SameGenerationAncestorCohorts(std::span<const int> p):idx(augment(p)),by_depth(idx.tree.n){
        for(int u:idx.po.at)by_depth[idx.tree.depth[u]].push_back(idx.po.first[u]);}
    int count(int v,int k)const{using namespace transport_detail;check(k>=0&&0<=v&&v<idx.tree.root);int h=idx.tree.depth[v];
        if(k>=h)return 0;
        int u=idx.jump(v,k);const auto &row=by_depth[h];
        return static_cast<int>(std::lower_bound(row.begin(),row.end(),idx.po.past[u])-std::lower_bound(row.begin(),row.end(),idx.po.first[u]))-1;}
};
} // namespace eez::daily
