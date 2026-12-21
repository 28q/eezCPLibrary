#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GlobalMinCut.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GlobalMinCut.hpp.html
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct GlobalCutEdge { int a,b; long long weight; };
struct GlobalMinCut { long long weight; std::vector<bool> side; };

// Stoer-Wagner. Each phase contracts the last two vertices of a maximum
// adjacency search and checks the cut isolating the last one.
inline GlobalMinCut global_min_cut(int n,std::span<const GlobalCutEdge> edges) {
    if (n<0) throw std::invalid_argument("negative graph size");
    std::vector<std::vector<long long>> w(n,std::vector<long long>(n));
    long long total=0;
    for (auto [u,v,x]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("min-cut vertex");
        if (x<0) throw std::invalid_argument("negative cut weight");
        if (u==v) continue;
        if (x>std::numeric_limits<long long>::max()-total)
            throw std::overflow_error("total cut edge weight overflow");
        total+=x;
        w[u][v]+=x; w[v][u]+=x;
    }
    if (n<2) return {0,std::vector<bool>(n,false)};
    std::vector<int> active(n);
    std::iota(active.begin(),active.end(),0);
    std::vector<std::vector<int>> members(n);
    for (int u=0;u<n;++u) members[u].push_back(u);
    GlobalMinCut best{total,std::vector<bool>(n,false)};
    best.side[0]=true;
    while (active.size()>1) {
        std::vector<long long> weight(n);
        std::vector<bool> used(n);
        int prev=-1;
        for (std::size_t i=0;i<active.size();++i) {
            int v=-1;
            std::size_t pos=0;
            for (std::size_t j=0;j<active.size();++j) {
                int u=active[j];
                if (!used[u] && (v<0 || weight[u]>weight[v])) { v=u; pos=j; }
            }
            if (i+1==active.size()) {
                if (weight[v]<best.weight) {
                    best={weight[v],std::vector<bool>(n,false)};
                    for (int u:members[v]) best.side[u]=true;
                }
                for (int u:active) if (u!=prev && u!=v) {
                    w[prev][u]+=w[v][u];
                    w[u][prev]=w[prev][u];
                }
                members[prev].insert(members[prev].end(),members[v].begin(),members[v].end());
                std::vector<int>().swap(members[v]);
                active[pos]=active.back(); active.pop_back();
                break;
            }
            used[v]=true; prev=v;
            for (int u:active) if (!used[u]) weight[u]+=w[v][u];
        }
    }
    return best;
}

} // namespace eez::daily
