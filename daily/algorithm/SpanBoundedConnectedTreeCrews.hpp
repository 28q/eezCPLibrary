#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::uint32_t span_bounded_connected_tree_crews(const std::vector<int>& p,const std::vector<std::int32_t>& h,std::uint32_t d,std::uint32_t mod){
    using namespace transport_detail;
    Tree t(p);check(h.size()==p.size() && mod);
    std::vector<std::vector<int>> a=t.child;
    for(int v:t.order)if(v!=t.root)a[v].push_back(p[v]);
    std::vector<U> ways(t.n);std::vector<std::pair<int,int>> q;U ans=0;
    for(int r=0;r<t.n;++r){
        q.clear();q.emplace_back(r,-1);ways[r]=1%mod;
        for(std::size_t i=0;i<q.size();++i){
            auto [v,from]=q[i];
            for(int u:a[v])if(u!=from && (h[u]>h[r] || (h[u]==h[r] && u>r)) && std::int64_t(h[u])-h[r]<=d){
                q.emplace_back(u,v);ways[u]=1%mod;
            }
        }
        for(auto it=q.rbegin();it!=q.rend();++it){auto [v,from]=*it;if(from!=-1)ways[from]=ways[from]*(1+ways[v])%mod;}
        ans=(ans+ways[r])%mod;
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
