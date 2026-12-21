#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeCardinalityCut.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeCardinalityCut.hpp.html
#include <algorithm>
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
struct TreeCutEdge { int u,v; std::int64_t weight; };
enum class TreeCutObjective { Minimize, Maximize };
struct TreeCardinalityCut {
    std::int64_t weight;
    std::vector<int> selected;
    std::vector<std::size_t> crossing_edges;
};

inline TreeCardinalityCut tree_cardinality_cut(int n,std::span<const TreeCutEdge> edges,
    int count,TreeCutObjective objective=TreeCutObjective::Minimize) {
    using I=std::int64_t;
    using Id=std::size_t;
    constexpr I max=std::numeric_limits<I>::max();
    if(n<0 || n==std::numeric_limits<int>::max() || count<0 || count>n)
        throw std::invalid_argument("invalid cardinality cut size");
    const bool invert=count>n-count;
    const Id cap=static_cast<Id>(invert?n-count:count),missing=edges.size();
    const int root=n;
    std::vector<std::vector<Id>> g(n);
    I magnitude=0;
    for(Id i=0;i<edges.size();++i) {
        const auto [u,v,w]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("cardinality cut edge");
        if(w< -max) throw std::overflow_error("cardinality cut weight magnitude");
        const I a=w<0?-w:w;
        if(a>max-magnitude) throw std::overflow_error("cardinality cut weight magnitude");
        magnitude+=a;
        g[u].push_back(i);g[v].push_back(i);
    }
    std::vector<std::vector<int>> children(n+1);
    std::vector<Id> incoming(n,missing);
    std::vector<bool> seen(n);
    std::vector<int> order{root};
    for(int s=0;s<n;++s) if(!seen[s]) {
        children[root].push_back(s);seen[s]=true;
        const Id start=order.size();order.push_back(s);
        for(Id i=start;i<order.size();++i) {
            const int u=order[i];
            for(Id id:g[u]) if(id!=incoming[u]) {
                const auto [a,b,w]=edges[id];(void)w;
                const int v=a==u?b:a;
                if(seen[v]) throw std::invalid_argument("cardinality cut requires a forest");
                seen[v]=true;incoming[v]=id;children[u].push_back(v);order.push_back(v);
            }
        }
    }
    struct Choice {Id child_count;int child_color;};
    using State=std::array<std::optional<I>,2>;
    std::vector<std::vector<State>> dp(n+1);
    std::vector<std::vector<std::array<Choice,2>>> choices(n);
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        auto& current=dp[u];
        current.resize(u!=root && cap>0?2:1);
        current[0][0]=0;
        if(current.size()==2) current[1][1]=0;
        for(int v:children[u]) {
            const I w=incoming[v]==missing?0:edges[incoming[v]].weight;
            const auto& child=dp[v];
            const Id width=std::min(cap+1,current.size()+child.size()-1);
            std::vector<State> next(width);
            choices[v].resize(width);
            for(Id a=0;a<current.size();++a) for(Id b=0;b<child.size() && a+b<width;++b)
                for(int color=0;color<2;++color) if(current[a][color])
                    for(int vc=0;vc<2;++vc) if(child[b][vc]) {
                        const I candidate=*current[a][color]+*child[b][vc]+(color==vc?0:w);
                        auto& value=next[a+b][color];
                        if(!value || (objective==TreeCutObjective::Minimize?candidate<*value:candidate>*value)) {
                            value=candidate; choices[v][a+b][color]={b,vc};
                        }
                    }
            current.swap(next);
        }
    }
    std::vector<Id> size(n+1);size[root]=cap;
    std::vector<int> color(n+1);
    for(int u:order) {
        Id s=size[u];
        for(auto it=children[u].rbegin();it!=children[u].rend();++it) {
            const int v=*it;
            const auto [a,b]=choices[v][s][color[u]];
            size[v]=a;color[v]=b;s-=a;
        }
    }
    TreeCardinalityCut out{*dp[root][cap][0],{},{}};
    for(int v=0;v<n;++v) if(bool(color[v])!=invert) out.selected.push_back(v);
    for(Id i=0;i<edges.size();++i) if(color[edges[i].u]!=color[edges[i].v]) out.crossing_edges.push_back(i);
    return out;
}
}  // namespace eez::daily
