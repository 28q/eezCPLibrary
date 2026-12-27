#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLineTerminalDistanceTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLineTerminalDistanceTotals.hpp.html
#include "detail/TransportRootIndex.hpp"
#include "../tree/VirtualForest.hpp"
#include <map>

namespace eez::daily {
struct SameLineTerminalDistanceTotals {
    static std::map<int,std::uint64_t> solve(std::span<const int> p,std::span<const int> color,std::span<const std::uint32_t> length){
        using namespace transport_detail;RootIndex t(p);int n=t.tree.n;check(p.size()==color.size()&&p.size()==length.size());
        std::map<int,std::vector<int>> groups;std::vector<U> depth(n);for(int v:t.tree.order){groups[color[v]].push_back(v);if(p[v]>=0)depth[v]=depth[p[v]]+length[v];}
        std::map<int,U> ans;for(const auto &[c,marked]:groups){U sum=0;auto v=make_virtual_forest(n,marked,{},[](int){return 0;},
                [&](int u){return t.po.first[u];},[&](int u){return t.po.past[u];},[&](int a,int b){return t.lca(a,b);});
            std::vector<int> s(v.vertices.size());for(int u:v.terminal_index)++s[u];
            for(auto it=v.order.rbegin();it!=v.order.rend();++it){int x=*it,y=v.parent[x];if(y<0)continue;
                U count=U(s[x])*(marked.size()-s[x]),w=depth[v.vertices[x]]-depth[v.vertices[y]];
                if(w&&count>std::numeric_limits<U>::max()/w)throw std::overflow_error("same line distance");
                sum=add(sum,w*count);s[y]+=s[x];}ans[c]=sum;}
        return ans;
    }
};
} // namespace eez::daily
