#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalSteinerForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalSteinerForest.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SteinerForestEdge { int u,v; std::uint64_t weight; };
struct SmallTerminalSteinerForest { std::uint64_t weight; std::vector<std::size_t> edges; };

inline std::optional<SmallTerminalSteinerForest> minimum_small_terminal_steiner_forest(
    int n,std::span<const SteinerForestEdge> edges,std::span<const std::pair<int,int>> demands,
    std::size_t max_states=2000000) {
    using Id=std::size_t;
    using U=std::uint64_t;
    using Mask=std::uint32_t;
    constexpr U inf=std::numeric_limits<U>::max();
    constexpr U limit=std::numeric_limits<std::int64_t>::max();
    if(n<0) throw std::invalid_argument("negative Steiner forest size");
    auto check=[&](int v) {if(v<0 || v>=n) throw std::out_of_range("Steiner forest vertex");};
    std::vector<std::vector<Id>> adj(n);
    U total=0;
    for(Id i=0;i<edges.size();++i) {
        const auto [a,b,w]=edges[i];check(a);check(b);
        if(w>limit-total) throw std::overflow_error("Steiner forest edge weight sum");
        total+=w;
        if(a!=b) {adj[a].push_back(i);adj[b].push_back(i);}
    }
    UnionFind groups(n);
    std::vector<bool> required(n);
    for(auto [a,b]:demands) {
        check(a);check(b);
        if(a!=b) {required[a]=required[b]=true;groups.merge(a,b);}
    }
    std::vector<int> terminals;
    std::vector<Mask> by_group(n);
    for(int v=0;v<n;++v) if(required[v]) {
        if(terminals.size()==16) throw std::length_error("at most 16 distinct Steiner terminals");
        by_group[groups.leader(v)]|=Mask{1}<<terminals.size();
        terminals.push_back(v);
    }
    if(terminals.empty()) return SmallTerminalSteinerForest{0,{}};
    const Mask masks=Mask{1}<<terminals.size();
    const Id width=n;
    if(masks>max_states/width) throw std::length_error("Steiner forest state budget");
    std::vector<Mask> group_mask;
    for(Mask m:by_group) if(m) group_mask.push_back(m);
    auto index=[&](Mask m,int v){return static_cast<Id>(m)*width+v;};
    auto other=[&](Id e,int a){return edges[e].u==a?edges[e].v:edges[e].u;};

    struct Record { U cost=inf;Id choice=0;bool move=false; };
    std::vector<Record> dp(static_cast<Id>(masks)*width);
    using Item=std::pair<U,int>;
    for(Mask m=1;m<masks;++m) {
        auto* current=dp.data()+index(m,0);
        if(std::has_single_bit(m)) current[terminals[std::countr_zero(m)]].cost=0;
        else for(Mask a=(m-1)&m;a;a=(a-1)&m) {
            const Mask b=m^a;
            if(a>=b) continue;
            const auto* left=dp.data()+index(a,0);
            const auto* right=dp.data()+index(b,0);
            for(int v=0;v<n;++v) if(left[v].cost!=inf && right[v].cost!=inf) {
                const U cost=left[v].cost+right[v].cost;
                if(cost<=total && cost<current[v].cost) current[v]={cost,a,false};
            }
        }
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
        for(int v=0;v<n;++v) if(current[v].cost!=inf) queue.emplace(current[v].cost,v);
        while(!queue.empty()) {
            auto [cost,u]=queue.top();queue.pop();
            if(current[u].cost!=cost) continue;
            for(Id id:adj[u]) {
                const int v=other(id,u);
                const U next=cost+edges[id].weight;
                if(next<=total && next<current[v].cost) {
                    current[v]={next,id,true};queue.emplace(next,v);
                }
            }
        }
    }

    const Mask combinations=Mask{1}<<group_mask.size();
    std::vector<Mask> combined(combinations),choice(combinations);
    std::vector<U> best(combinations,inf);
    best[0]=0;
    for(Mask g=1;g<combinations;++g) {
        combined[g]=combined[g&(g-1)]|group_mask[std::countr_zero(g)];
        const Mask low=g&-g;
        for(Mask sub=g;sub;sub=(sub-1)&g) if(sub&low) {
            const Mask terminals_here=combined[sub];
            const int root=terminals[std::countr_zero(terminals_here)];
            const U tree=dp[index(terminals_here,root)].cost,tail=best[g^sub];
            if(tree!=inf && tail!=inf && tree+tail<=total && tree+tail<best[g]) {
                best[g]=tree+tail;choice[g]=sub;
            }
        }
    }
    if(best.back()==inf) return std::nullopt;
    std::vector<std::pair<Mask,int>> pending;
    for(Mask g=combinations-1;g;g^=choice[g]) {
        const Mask m=combined[choice[g]];
        pending.emplace_back(m,terminals[std::countr_zero(m)]);
    }
    std::vector<bool> used_state(dp.size()),selected(edges.size());
    while(!pending.empty()) {
        const auto [m,v]=pending.back();pending.pop_back();
        const Id at=index(m,v);
        if(used_state[at]) continue;
        used_state[at]=true;
        const auto [cost,take,move]=dp[at];(void)cost;
        if(move) {selected[take]=true;pending.emplace_back(m,other(take,v));}
        else if(take) {pending.emplace_back(static_cast<Mask>(take),v);pending.emplace_back(m^static_cast<Mask>(take),v);}
    }
    UnionFind forest(n);
    SmallTerminalSteinerForest out{0,{}};
    for(Id i=0;i<selected.size();++i) if(selected[i] && forest.merge(edges[i].u,edges[i].v)) {
        out.edges.push_back(i);out.weight+=edges[i].weight;
    }
    if(out.weight!=best.back()) throw std::logic_error("Steiner forest witness invariant");
    return out;
}

}  // namespace eez::daily
