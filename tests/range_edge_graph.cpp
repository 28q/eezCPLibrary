#include "../daily/graph/RangeEdgeGraph.hpp"

#include <algorithm>
#include <cassert>
#include <random>

using eez::daily::RangeEdgeGraph;
using Mat = std::vector<std::vector<long long>>;
constexpr long long inf = 1000000;

static Mat distances(const RangeEdgeGraph::Graph& g) {
    int n=int(g.size());
    Mat d(n,std::vector<long long>(n,inf));
    for (int u=0;u<n;++u) {
        d[u][u]=0;
        for (auto [v,w]:g[u]) d[u][v]=std::min(d[u][v],w);
    }
    for (int k=0;k<n;++k)
        for (int u=0;u<n;++u) if (d[u][k]!=inf)
            for (int v=0;v<n;++v) if (d[k][v]!=inf)
                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);
    return d;
}
int main() {
    std::mt19937 rng(985314);
    for (int t=0;t<1800;++t) {
        int n=rng()%13, q=rng()%17;
        RangeEdgeGraph graph(n);
        RangeEdgeGraph::Graph direct(n);
        for (int j=0;j<q;++j) {
            int a=rng()%(n+1), b=rng()%(n+1), c=rng()%(n+1), d=rng()%(n+1);
            if (a>b) std::swap(a,b);
            if (c>d) std::swap(c,d);
            const bool acyclic=t%3==0;
            if (acyclic && b>c) continue;
            long long w=static_cast<long long>(rng()%17)-(acyclic?8:0);
            auto before=graph.graph().size();
            graph.add(a,b,c,d,w);
            assert(graph.graph().size()==before+(a<b && c<d));
            for (int u=a;u<b;++u)
                for (int v=c;v<d;++v) direct[u].emplace_back(v,w);
        }
        assert(graph.original_vertices()==n);
        auto a=distances(graph.graph()), b=distances(direct);
        for (int u=0;u<n;++u)
            for (int v=0;v<n;++v) assert(a[u][v]==b[u][v]);
    }
    RangeEdgeGraph g(0);
    bool failed=false;
    try { g.add(0,0,0,1,-1); }
    catch (const std::out_of_range&) { failed=true; }
    assert(failed && g.graph().empty());
}
