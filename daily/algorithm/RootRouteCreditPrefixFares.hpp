#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootRouteCreditPrefixFares.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootRouteCreditPrefixFares.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct RootRouteCreditPrefixFares {
    static std::vector<int> counts(const std::vector<int>& p,const std::vector<std::uint32_t>& credit,const std::vector<std::uint32_t>& fare) {
        using namespace transport_detail;Tree t(p);check(credit.size()==p.size()&&fare.size()==p.size()&&!credit[t.root]&&!fare[t.root]);
        std::vector<U>a(t.n),b(t.n),path;for(int v:t.order)if(p[v]>=0){a[v]=a[p[v]]+credit[v];b[v]=b[p[v]]+fare[v];}
        std::vector<int>ans(t.n);std::vector<std::pair<int,bool>>s{{t.root,false}};while(!s.empty()){auto [v,end]=s.back();s.pop_back();
            if(end){path.pop_back();continue;}path.push_back(b[v]);ans[v]=static_cast<int>(std::upper_bound(path.begin(),path.end(),a[v])-path.begin()-1);
            s.emplace_back(v,true);for(int u:t.child[v])s.emplace_back(u,false);}
        return ans;
    }
};
} // namespace eez::daily
