#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphGameRetrograde.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GraphGameRetrograde.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
enum class GraphGameOutcome { draw, win, lose };
struct GraphGameState {
    GraphGameOutcome outcome=GraphGameOutcome::draw;
    int plies=-1;  // A winner minimizes termination time, a loser maximizes it.
    int next=-1;
};

inline std::vector<GraphGameState> solve_graph_game(const std::vector<std::vector<int>>& graph) {
    using Size=std::size_t;
    if (graph.size()>static_cast<Size>(std::numeric_limits<int>::max()))
        throw std::length_error("game graph size");
    const int n=static_cast<int>(graph.size());
    using Outcome=GraphGameOutcome;
    std::vector<GraphGameState> ans(n);
    std::vector<std::vector<int>> reverse(n);
    std::vector<Size> remaining(n);
    std::vector<int> queue;
    for (int u=0;u<n;++u) {
        remaining[u]=graph[u].size();
        if (!remaining[u]) { ans[u]={Outcome::lose,0,-1}; queue.push_back(u); }
        for (int v:graph[u]) {
            if (v<0 || v>=n) throw std::out_of_range("game graph edge");
            reverse[v].push_back(u);
        }
    }
    for (Size i=0;i<queue.size();++i) {
        const int v=queue[i];
        for (int u:reverse[v]) if (ans[u].outcome==Outcome::draw) {
            if (ans[v].outcome==Outcome::lose) {
                ans[u]={Outcome::win,ans[v].plies+1,v};
                queue.push_back(u);
            } else if (--remaining[u]==0) {
                ans[u]={Outcome::lose,ans[v].plies+1,v};
                queue.push_back(u);
            }
        }
    }
    for (int u=0;u<n;++u) if (ans[u].outcome==Outcome::draw)
        for (int v:graph[u]) if (ans[v].outcome==Outcome::draw) { ans[u].next=v; break; }
    return ans;
}
}  // namespace eez::daily
