#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/WeightedForestDomination.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/WeightedForestDomination.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
enum class DominationSite { Free, Required, Forbidden };
struct ForestDominationVertex {
    std::int64_t cost;
    bool must_be_covered=true;
    DominationSite site=DominationSite::Free;
};
struct WeightedForestDomination { std::int64_t cost; std::vector<int> selected; };

inline std::optional<WeightedForestDomination> minimum_weight_forest_domination(
    std::span<const ForestDominationVertex> vertices,std::span<const std::pair<int,int>> edges) {
    using Id=std::size_t;
    using I=std::int64_t;
    using Cost=std::optional<I>;
    if(vertices.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("weighted forest domination size");
    const int n=static_cast<int>(vertices.size());
    constexpr I max=std::numeric_limits<I>::max();
    I magnitude=0;
    for(const auto& x:vertices) {
        if(x.cost< -max) throw std::overflow_error("domination absolute cost");
        const I a=x.cost<0?-x.cost:x.cost;
        if(a>max-magnitude) throw std::overflow_error("domination absolute sum");
        magnitude+=a;
        if(x.site!=DominationSite::Free && x.site!=DominationSite::Required && x.site!=DominationSite::Forbidden)
            throw std::invalid_argument("unknown domination site rule");
    }
    std::vector<std::vector<std::pair<int,Id>>> g(n);
    for(Id id=0;id<edges.size();++id) {
        const auto [u,v]=edges[id];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("domination edge vertex");
        g[u].emplace_back(v,id);g[v].emplace_back(u,id);
    }
    std::vector<std::vector<int>> children(n);
    std::vector<int> order,roots;
    std::vector<bool> seen(n);
    std::vector<Id> incoming(n,edges.size());
    for(int s=0;s<n;++s) if(!seen[s]) {
        const Id start=order.size();
        roots.push_back(s);order.push_back(s);seen[s]=true;
        for(Id i=start;i<order.size();++i) {
            const int u=order[i];
            for(auto [v,e]:g[u]) if(e!=incoming[u]) {
                if(seen[v]) throw std::invalid_argument("domination requires forest edges");
                seen[v]=true;incoming[v]=e;children[u].push_back(v);order.push_back(v);
            }
        }
    }

    enum { Picked,Covered,Pending };
    using State=std::array<Cost,3>;
    std::vector<State> dp(n);
    std::vector<int> covered_flag(n);
    struct Choice {int old_flag,child_state;};
    std::vector<std::array<Choice,2>> decisions(n);
    auto best=[](const auto& costs,int limit) {
        int k=-1;
        for(int j=0;j<limit;++j) if(costs[j] && (k<0 || *costs[j]<*costs[k])) k=j;
        return k;
    };
    auto add=[](Cost a,Cost b)->Cost {if(a && b) return *a+*b;return std::nullopt;};
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        Cost picked=vertices[u].cost;
        std::array<Cost,2> no_pick{I{0},std::nullopt};
        for(int v:children[u]) {
            const State& d=dp[v];
            const int j=best(d,3);
            picked=add(picked,j<0?Cost{}:d[j]);
            std::array<Cost,2> next;
            for(int flag=0;flag<2;++flag) if(no_pick[flag])
                for(int st=0;st<2;++st) if(d[st]) {
                    const int updated=flag || st==Picked;
                    const I val=*no_pick[flag]+*d[st];
                    if(!next[updated] || val<*next[updated]) {
                        next[updated]=val;
                        decisions[v][updated]={flag,st};
                    }
                }
            no_pick=next;
        }
        if(vertices[u].site!=DominationSite::Forbidden) dp[u][Picked]=picked;
        if(vertices[u].site!=DominationSite::Required) {
            const int c=vertices[u].must_be_covered?1:best(no_pick,2);
            if(c>=0) { dp[u][Covered]=no_pick[c];covered_flag[u]=c; }
            if(vertices[u].must_be_covered) dp[u][Pending]=no_pick[0];
        }
    }
    WeightedForestDomination ans{0,{}};
    std::vector<int> state(n);
    for(int s:roots) {
        const int q=best(dp[s],2);
        if(q<0) return std::nullopt;
        state[s]=q;ans.cost+=*dp[s][q];
    }
    for(int u:order) {
        if(state[u]==Picked) {
            for(int v:children[u]) state[v]=best(dp[v],3);
        } else {
            int flag=state[u]==Pending?0:covered_flag[u];
            for(auto it=children[u].rbegin();it!=children[u].rend();++it) {
                auto [old,st]=decisions[*it][flag];
                state[*it]=st;flag=old;
            }
        }
    }
    for(int u=0;u<n;++u) if(state[u]==Picked) ans.selected.push_back(u);
    return ans;
}
}  // namespace eez::daily
