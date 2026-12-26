#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
inline std::uint32_t pairwise_equidistant_tree_meetings(const std::vector<int>& p,int k,std::uint32_t mod){
    using namespace transport_detail;
    Tree t(p);check(k>=0 && mod);
    if(k>t.n)return 0;
    if(k==0)return 1%mod;
    if(k==1)return t.n%mod;
    if(k==2)return U(t.n)*(t.n-1)/2%mod;
    auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);
    U ans=0;
    for(int center=0;center<t.n;++center){
        if(size(adj[center].size())<k)continue;
        std::vector<std::vector<int>> by(t.n);
        for(int u:adj[center]){
            std::vector<int> freq(2);std::vector<std::tuple<int,int,int>> stack{{u,center,1}};
            while(!stack.empty()){auto [v,prev,d]=stack.back();stack.pop_back();if(d>=size(freq.size()))freq.push_back(0);
                ++freq[d];for(int w:adj[v])if(w!=prev)stack.emplace_back(w,v,d+1);}
            for(int d=1;d<size(freq.size());++d)by[d].push_back(freq[d]);
        }
        for(const auto& counts:by)if(size(counts.size())>=k){
            std::vector<U> ways(k+1);ways[0]=1%mod;
            for(int cnt:counts)for(int i=k;i>0;--i)ways[i]=(ways[i]+ways[i-1]*U(cnt))%mod;
            ans=(ans+ways[k])%mod;
        }
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
