#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualThirdsTreeCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualThirdsTreeCuts.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
#include <numeric>

namespace eez::daily {
struct EqualThirdsTreeCuts {
    static std::optional<std::pair<int,int>> choose(const std::vector<int>& p,const std::vector<std::int32_t>& w){
        transport_detail::Tree t(p);transport_detail::check(p.size()==w.size());
        std::int64_t all=std::accumulate(w.begin(),w.end(),std::int64_t(0));
        if(all%3)return std::nullopt;
        std::vector<std::int64_t>a(w.begin(),w.end());int first=-1;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(p[v]<0)break;
            if(a[v]==all/3){if(first>=0)return std::pair{first,v};first=v;}else a[p[v]]+=a[v];
        }
        return std::nullopt;
    }
};
} // namespace eez::daily
