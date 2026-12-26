#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstReturnColorTreePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstReturnColorTreePaths.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <utility>

namespace eez::daily {
inline std::uint64_t first_return_color_tree_paths(const std::vector<int>& parent,const std::vector<int>& color) {
    using namespace transport_detail;
    Tree t(parent); check(color.size()==parent.size());
    std::vector<std::map<int,U>> m(t.n);
    U ans=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it) {
        int v=*it;
        for(int w:t.child[v]) {
            auto found=m[w].find(color[v]);
            if(found!=m[w].end()){ ans+=found->second; m[w].erase(found); }
            if(m[v].size()<m[w].size()) m[v].swap(m[w]);
            for(auto [c,k]:m[w]){ auto& x=m[v][c]; ans+=x*k; x+=k; }
            m[w].clear();
        }
        m[v][color[v]]=1;
    }
    return ans;
}
} // namespace eez::daily
