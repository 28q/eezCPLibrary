#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumRouteLabelMultiplicity.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumRouteLabelMultiplicity.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct MaximumRouteLabelMultiplicity {
    static std::optional<int> value(const std::vector<int>& label,const std::vector<std::pair<int,int>>& arc) {
        using namespace transport_detail;int n=size(label.size());size(arc.size());std::vector<std::vector<int>> out(n);std::vector<int> deg(n);
        for(auto [u,v]:arc){check(u>=0&&u<n&&v>=0&&v<n);out[u].push_back(v);++deg[v];}
        std::vector<int> order;for(int v=0;v<n;++v)if(!deg[v])order.push_back(v);
        for(std::size_t i=0;i<order.size();++i)for(int u:out[order[i]])if(!--deg[u])order.push_back(u);
        if(size(order.size())!=n)return std::nullopt;
        auto colors=label;std::sort(colors.begin(),colors.end());colors.erase(std::unique(colors.begin(),colors.end()),colors.end());
        int best=0;for(int c:colors){std::vector<int>d(n);for(int v:order){d[v]+=label[v]==c;best=std::max(best,d[v]);for(int u:out[v])d[u]=std::max(d[u],d[v]);}}
        return best;
    }
};
} // namespace eez::daily
