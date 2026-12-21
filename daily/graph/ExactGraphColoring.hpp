#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactGraphColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html
#include <algorithm>
#include <bit>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ExactColoring {
    int color_count;
    std::vector<int> color;  // Colors numbered from zero.
};

// DSATUR branch and bound on n <= 63. Exponential worst case.
inline ExactColoring exact_graph_coloring(int n,std::span<const std::pair<int,int>> edges) {
    using Mask=std::uint64_t;
    if (n<0 || n>63) throw std::invalid_argument("graph coloring requires 0 <= n <= 63");
    std::vector<Mask> adj(n);
    auto bit=[](int u) { return Mask{1}<<u; };
    for (auto [u,v]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("graph coloring vertex");
        if (u==v) throw std::invalid_argument("self-loop has no coloring");
        adj[u]|=bit(v); adj[v]|=bit(u);
    }
    const Mask all=bit(n)-1;
    std::vector<Mask> adjacent_colors(n);
    std::vector<int> now(n,-1);
    auto pick=[&](Mask left) {
        int u=-1,best_sat=-1,best_degree=-1;
        for (Mask todo=left;todo;todo&=todo-1) {
            const int v=std::countr_zero(todo);
            const int sat=std::popcount(adjacent_colors[v]),degree=std::popcount(adj[v]&left);
            if (sat>best_sat || (sat==best_sat && degree>best_degree)) {
                best_sat=sat; best_degree=degree; u=v;
            }
        }
        return u;
    };
    auto put=[&](int v,int c,Mask left) {
        Mask changed=0;
        for (Mask todo=adj[v]&left;todo;todo&=todo-1) {
            const int w=std::countr_zero(todo);
            if (!(adjacent_colors[w]&bit(c))) {
                adjacent_colors[w]|=bit(c); changed|=bit(w);
            }
        }
        now[v]=c;
        return changed;
    };
    int colors=0;
    for (Mask left=all;left;) {
        const int v=pick(left),c=std::countr_one(adjacent_colors[v]);
        left^=bit(v); put(v,c,left); colors=std::max(colors,c+1);
    }
    ExactColoring best{colors,now};
    std::fill(adjacent_colors.begin(),adjacent_colors.end(),0);
    int lower=0;
    for (int start=0;start<n;++start) {
        int size=1;
        for (Mask candidate=adj[start];candidate;) {
            int choose=-1, degree=-1;
            for (Mask todo=candidate;todo;todo&=todo-1) {
                const int v=std::countr_zero(todo),d=std::popcount(adj[v]&candidate);
                if (d>degree) { degree=d; choose=v; }
            }
            ++size; candidate&=adj[choose];
        }
        lower=std::max(lower,size);
    }
    auto dfs=[&](auto&& self,Mask left,int used)->void {
        if (lower==best.color_count || used>=best.color_count) return;
        if (!left) { best={used,now}; return; }
        const int v=pick(left);
        left^=bit(v);
        const Mask allow=((bit(used)-1)&~adjacent_colors[v]) | (used+1<best.color_count ? bit(used) : 0);
        for (Mask colors_left=allow;colors_left && lower<best.color_count;colors_left&=colors_left-1) {
            const int c=std::countr_zero(colors_left);
            const Mask changes=put(v,c,left);
            self(self,left,used+int(c==used));
            for (Mask todo=changes;todo;todo&=todo-1) adjacent_colors[std::countr_zero(todo)]^=bit(c);
        }
    };
    if (lower<best.color_count) dfs(dfs,all,0);
    return best;
}
}  // namespace eez::daily
