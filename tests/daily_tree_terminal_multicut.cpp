#include "../daily/tree/TreeTerminalMulticut.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    std::mt19937 rng(90848);
    for (int trial = 0; trial < 5400; ++trial) {
        int n = rng()%12;
        std::vector<int> labels(n);
        std::vector<TerminalMulticutEdge> edges;
        for (int u = 0; u < n; ++u) {
            labels[u] = static_cast<int>(rng()%5)-1;
            if (u && rng()%6) edges.push_back({u,static_cast<int>(rng()%u),static_cast<long long>(rng()%20)});
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        auto evaluate = [&](int cut) -> long long {
            long long sum = 0;
            std::vector<std::vector<int>> g(n);
            for (std::size_t e = 0; e < edges.size(); ++e) {
                auto [u,v,w] = edges[e];
                if (cut>>e&1) sum += w;
                else { g[u].push_back(v); g[v].push_back(u); }
            }
            std::vector<bool> seen(n);
            for (int v = 0; v < n; ++v) if (!seen[v]) {
                int known = -1;
                std::vector<int> todo{v}; seen[v] = true;
                while (!todo.empty()) {
                    int u = todo.back(); todo.pop_back();
                    if (labels[u] >= 0) {
                        if (known >= 0 && known != labels[u]) return -1;
                        known = labels[u];
                    }
                    for (int w : g[u]) if (!seen[w]) { seen[w] = true; todo.push_back(w); }
                }
            }
            return sum;
        };
        long long best = 999;
        for (int cut = 0; cut < (1<<edges.size()); ++cut) {
            const auto v = evaluate(cut);
            if (v >= 0) best = std::min(best,v);
        }
        const auto a = minimum_tree_terminal_multicut(labels,edges);
        int mask = 0;
        for (auto e : a.removed_edges) {
            assert(e < edges.size() && !(mask>>e&1));
            mask |= 1<<e;
        }
        assert(a.cost == best && evaluate(mask) == best);
    }
    constexpr int n = 170001;
    std::vector<int> label(n,-1);
    label[0] = 23; label[n-1] = 900;
    std::vector<TerminalMulticutEdge> chain;
    for (int i = 1; i < n; ++i) chain.push_back({i-1,i,i == n/2 ? 1 : 15});
    const auto a = minimum_tree_terminal_multicut(label,chain);
    assert(a.cost == 1 && a.removed_edges == std::vector<std::size_t>{n/2-1});
    const auto max = std::numeric_limits<long long>::max();
    const std::vector<int> colors{0,1};
    assert(minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{ {0,1,max-1} }).cost == max-1);
    try {
        (void)minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{ {0,1,1}, {1,0,1} });
        assert(false);
    } catch (const std::invalid_argument&) {}
}
