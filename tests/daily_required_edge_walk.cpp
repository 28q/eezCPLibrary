#include "../daily/graph/RequiredEdgeWalk.hpp"
#include "../daily/graph/FloydWarshall.hpp"
#include <cassert>
#include <functional>
#include <queue>
#include <random>
#include <sstream>
#include <tuple>

using namespace eez::daily;
static void sample(const char* input, const std::vector<long long>& expect) {
    std::istringstream in(input);
    int n,m,q;
    in>>n>>m;
    std::vector<RequiredWalkEdge> edges;
    std::vector<FloydWarshall::Edge> arcs;
    for (int i=0; i<m; ++i) {
        int u,v; long long w;
        in>>u>>v>>w;
        edges.push_back({--u,--v,w,true});
        arcs.push_back({u,v,w}); arcs.push_back({v,u,w});
    }
    const FloydWarshall d(n,arcs);
    in>>q;
    std::vector<long long> out;
    while (q--) {
        int k; in>>k;
        std::vector<RequiredWalkEdge> r;
        while (k--) { int e; in>>e; r.push_back(edges[e-1]); }
        out.push_back(minimum_required_edge_walk(0,n-1,r,[&](int u,int v){return d.distance(u,v);})->cost);
    }
    assert(out==expect);
}
int main() {
    std::mt19937 rng(700165);
    for (int trial=0; trial<4000; ++trial) {
        int n=1+rng()%7, k=rng()%7, src=rng()%n, dst=rng()%n;
        std::vector<std::vector<std::tuple<int,long long,int>>> g(n);
        std::vector<FloydWarshall::Edge> arcs;
        std::vector<RequiredWalkEdge> must;
        auto insert=[&](int u,int v,long long w,int id) {
            g[u].emplace_back(v,w,id); arcs.push_back({u,v,w});
        };
        for (int j=rng()%20;j;--j) insert(rng()%n,rng()%n,rng()%14,-1);
        for (int i=0;i<k;++i) {
            const int u=rng()%n,v=rng()%n;
            long long w=rng()%20; bool rev=rng()%2;
            insert(u,v,w,i);
            if (rev) insert(v,u,w,i);
            must.push_back({u,v,w,rev});
        }
        // Independent shortest walks in the original graph crossed with serviced-edge masks.
        const int full=(1<<k)-1;
        using Item=std::pair<long long,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pq;
        const long long inf=9999999;
        std::vector<long long> oracle(n*(full+1),inf);
        oracle[src]=0; pq.emplace(0,src);
        while (!pq.empty()) {
            auto [w,id]=pq.top(); pq.pop();
            if (oracle[id]!=w) continue;
            for (auto [v,c,i]:g[id%n]) {
                const auto to=(((id/n)|(i<0?0:(1<<i)))*n+v);
                if (w+c<oracle[to]) { oracle[to]=w+c; pq.emplace(w+c,to); }
            }
        }
        const FloydWarshall f(n,arcs);
        auto d=[&](int u,int v){return f.distance(u,v);};
        const auto ans=minimum_required_edge_walk(src,dst,must,d);
        assert(bool(ans)==(oracle[full*n+dst]!=inf));
        if (!ans) continue;
        assert(ans->cost==oracle[full*n+dst]);
        int mask=0, p=src;
        long long cost=0;
        for (auto step:ans->service) {
            assert(step.index<must.size() && !(mask>>step.index&1));
            mask|=1<<step.index;
            auto [u,v,w,rev]=must[step.index];
            if (step.reversed) { assert(rev); std::swap(u,v); }
            const auto link=d(p,u);
            assert(link);
            cost+=*link+w; p=v;
        }
        assert(mask==full && d(p,dst) && cost+*d(p,dst)==ans->cost);
    }
    sample("3 5 1 2 10 1 3 20 1 3 30 2 3 15 2 3 25 2 1 1 2 3 5",{25,70});
    sample("6 6 1 5 1 2 5 1 2 4 1 3 4 1 3 6 1 1 6 1 2 5 1 2 3 4 5 1 5",{5,3});
    sample("5 5 1 2 1000000000 2 3 1000000000 3 4 1000000000 4 5 1000000000 1 5 1000000000 1 1 3",{4000000000LL});
    auto z=[](int,int){return std::optional<long long>{0};};
    const auto max=std::numeric_limits<long long>::max();
    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{ {0,0,max} },z)->cost==max);
    try {
        (void)minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{ {0,0,max}, {0,0,1} },z);
        assert(false);
    } catch (const std::overflow_error&) {}
    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>(16,{0,0,1}),z)->cost==16);
}
