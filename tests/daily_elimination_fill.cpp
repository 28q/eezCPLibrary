#include "../daily/graph/EliminationFill.hpp"

#include <cassert>
#include <random>
#include <set>

using Pair = std::pair<int,int>;
using eez::daily::elimination_fill;

int main() {
    std::mt19937 rng(473279);
    for (int t = 0; t < 7200; ++t) {
        const int n = static_cast<int>(rng()%16);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),rng);
        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));
        std::vector<Pair> edges;
        const auto density = rng()%101;
        for (int i = 0; i < n; ++i) {
            if (rng()%5 == 0) edges.emplace_back(i,i);
            for (int j = i+1; j < n; ++j) if (rng()%100 < density) {
                adj[i][j] = adj[j][i] = true;
                edges.emplace_back(i,j);
                if (rng()%5 == 0) edges.emplace_back(j,i);
            }
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        const auto actual = elimination_fill(order,edges);
        std::set<Pair> fill;
        int width = 0;
        for (int i = 0; i < n; ++i) {
            const int v = order[i];
            std::vector<int> later;
            for (int j = i+1; j < n; ++j) if (adj[v][order[j]]) later.push_back(order[j]);
            assert(actual.later_neighbors[v] == later);
            assert(actual.parent[v] == (later.empty() ? -1 : later.front()));
            width = std::max(width,static_cast<int>(later.size()));
            for (std::size_t j = 0; j < later.size(); ++j)
                for (std::size_t k = j+1; k < later.size(); ++k) {
                    const auto u = later[j], w = later[k];
                    if (!adj[u][w]) fill.emplace(u,w);
                    adj[u][w] = adj[w][u] = true;
                }
        }
        assert(actual.width == width && actual.fill_edges.size() == fill.size());
        assert((std::set<Pair>{actual.fill_edges.begin(),actual.fill_edges.end()} == fill));
    }
    bool invalid = false;
    const std::vector<int> repeated{0,0};
    try { (void)elimination_fill(repeated,{}); }
    catch (const std::invalid_argument&) { invalid = true; }
    assert(invalid);
    std::vector<int> order(160001);
    std::iota(order.begin(),order.end(),0);
    std::vector<Pair> edges;
    for (int i = 1; i < static_cast<int>(order.size()); ++i) edges.emplace_back(i-1,i);
    const auto chain = elimination_fill(order,edges);
    assert(chain.width == 1 && chain.fill_edges.empty());
    order.resize(1201);
    edges.resize(1200);
    for (int i = 0; i < 1200; ++i) edges[i] = {0,i+1};
    const auto star = elimination_fill(order,edges);
    assert(star.width == 1200 && star.fill_edges.size() == 1200*1199/2);
}
