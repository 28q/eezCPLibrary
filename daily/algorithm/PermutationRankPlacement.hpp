// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRankPlacement.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRankPlacement.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "../graph/EulerTrailCover.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <numeric>
#include <optional>
namespace eez::daily::arrangement {
struct ForcedForwardSwapMatchPlan {int matches{};std::vector<int> partner;};
// Each i=0..N-2 must swap with j>i; maximize matches with target.
inline ForcedForwardSwapMatchPlan maximize_forced_forward_swap_matches(const std::vector<int>& a,const std::vector<int>& b){
    int n=detail::size(a.size());if(b.size()!=a.size())throw std::invalid_argument("match array size");
    if(n<=1)return {n&&!a.empty()&&a[0]==b[0]?1:0,{}};
    std::vector<int> values=a;values.insert(values.end(),b.begin(),b.end());std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());
    auto idx=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};
    std::vector<std::pair<int,int>> edges;edges.reserve(n);for(int i=0;i<n;++i)edges.emplace_back(idx(b[i]),idx(a[i]));
    auto trails=eez::daily::minimum_euler_trail_cover(int(values.size()),edges,eez::daily::EulerGraph::directed);
    std::vector<int> order;order.reserve(n);for(auto& t:trails)for(auto id:t.edges)order.push_back(int(id));
    if(int(order.size())!=n)throw std::logic_error("Euler trail cover size");
    std::vector<int> desired(n),cur(n),pos(n);int matches=0;
    for(int i=0;i<n;++i){int u=order[i],v=order[(i+1)%n];desired[v]=u;matches+=a[u]==b[v];}
    std::iota(cur.begin(),cur.end(),0);std::iota(pos.begin(),pos.end(),0);
    ForcedForwardSwapMatchPlan out;out.matches=matches;
    for(int i=0;i+1<n;++i){int j=pos[desired[i]];if(j<=i)throw std::logic_error("forward swap cycle invariant");
        out.partner.push_back(j);std::swap(cur[i],cur[j]);pos[cur[i]]=i;pos[cur[j]]=j;
    }
    return out;
}
// Each (a,b,d) means rank[a]-rank[b]=d. Return all feasible rank bitmasks.
inline std::optional<std::vector<unsigned>> possible_ranks_from_differences(int n,const std::vector<std::array<int,3>>& constraints){
    if(n<0||n>18)throw std::invalid_argument("rank placement subset limit");
    std::vector<std::vector<std::pair<int,int>>> adj(n);
    for(auto [a,b,d]:constraints){
        if(a<0||a>=n||b<0||b>=n||d<=-n||d>=n)return std::nullopt;
        adj[a].emplace_back(b,-d);adj[b].emplace_back(a,d);
    }
    std::vector<int> offset(n),group(n,-1);std::vector<std::vector<int>> comp;std::vector<std::vector<unsigned>> placements;
    for(int root=0;root<n;++root)if(group[root]<0){
        int id=int(comp.size());std::vector<int> q{root};group[root]=id;
        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto[v,d]:adj[u]){
            if(group[v]>=0){if(offset[v]!=offset[u]+d)return std::nullopt;}
            else{offset[v]=offset[u]+d;group[v]=id;q.push_back(v);}
        }}
        int mn=offset[root],mx=mn;for(int v:q){mn=std::min(mn,offset[v]);mx=std::max(mx,offset[v]);}
        if(mx-mn>=n)return std::nullopt;
        unsigned base=0;for(int v:q){offset[v]-=mn;unsigned bit=1U<<offset[v];if(base&bit)return std::nullopt;base|=bit;}
        std::vector<unsigned> opts;for(int s=0;s+(mx-mn)<n;++s)opts.push_back(base<<s);
        comp.push_back(std::move(q));placements.push_back(std::move(opts));
    }
    int c=int(comp.size());unsigned full=(1U<<n)-1,S=full+1;
    std::vector<std::vector<char>> pre(c+1,std::vector<char>(S)),suf=pre;pre[0][0]=suf[c][0]=1;
    for(int i=0;i<c;++i)for(unsigned mask=0;mask<S;++mask)if(pre[i][mask])for(unsigned p:placements[i])if(!(mask&p))pre[i+1][mask|p]=1;
    if(!pre[c][full])return std::nullopt;
    for(int i=c-1;i>=0;--i)for(unsigned mask=0;mask<S;++mask)if(suf[i+1][mask])for(unsigned p:placements[i])if(!(mask&p))suf[i][mask|p]=1;
    std::vector<unsigned> res(n);
    for(int i=0;i<c;++i)for(int s=0;s<int(placements[i].size());++s){unsigned p=placements[i][s];bool good=false;
        for(unsigned mask=0;mask<S;++mask)if(pre[i][mask]&&!(mask&p)&&suf[i+1][full^(mask|p)]){good=true;break;}
        if(good)for(int v:comp[i])res[v]|=1U<<(offset[v]+s);
    }
    return res;
}
}
