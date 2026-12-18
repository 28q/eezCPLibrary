#include "../daily/graph/DirectedReachabilityBatch.hpp"
#include "../daily/graph/ProductShortestPath.hpp"
#include "../daily/graph/ShortestWalkCount.hpp"
#include "../daily/tree/NearestActiveTreeVertex.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <queue>
#include <random>

using P=std::pair<int,int>;
using namespace eez::daily;

static std::vector<std::vector<int>> distances(const std::vector<std::vector<int>>& graph) {
    int n=int(graph.size());
    std::vector<std::vector<int>> d(n,std::vector<int>(n,-1));
    for (int i=0;i<n;++i) {
        std::vector<int> q{i};
        d[i][i]=0;
        for (std::size_t j=0;j<q.size();++j)
            for (int v:graph[q[j]]) if (d[i][v]<0) { d[i][v]=d[i][q[j]]+1; q.push_back(v); }
    }
    return d;
}

int main() {
    std::mt19937 rng(722115);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1250;++rep) {
        int n=1+r(36);
        std::vector<std::vector<int>> g(n);
        for (int m=r(70);m--; ) { int a=r(n),b=r(n); g[a].push_back(b); }
        std::vector<P> q;
        for (int j=0;j<80;++j) q.emplace_back(r(n),r(n));
        const auto got=directed_reachability_batch(g,q);
        const auto d=distances(g);
        for (int i=0;i<int(q.size());++i) assert(got[i]==(d[q[i].first][q[i].second]>=0));
    }
    for (int rep=0;rep<1000;++rep) {
        const int n=1+r(8),s=r(n);
        WeightedDigraph g(n);
        for (int m=r(23);m--; ) { int a=r(n),b=r(n); g[a].push_back({b,r(8)}); }
        const auto mod=rep%3 ? std::uint64_t(1+r(1000)) : std::numeric_limits<std::uint64_t>::max();
        const auto got=count_shortest_walks(g,s,mod);
        constexpr int inf=1000000;
        std::vector<int> d(n,inf); d[s]=0;
        for (int pass=0;pass<n;++pass)
            for (int u=0;u<n;++u) for (auto [v,w]:g[u]) d[v]=std::min(d[v],d[u]+int(w));
        std::vector<std::vector<int>> adj(n);
        for (int u=0;u<n;++u) for (auto [v,w]:g[u])
            if (d[u]<inf && d[u]+w==d[v]) adj[u].push_back(v);
        const auto dc=distances(adj);
        for (int t=0;t<n;++t) {
            assert(bool(got.paths.dist[t])==(d[t]<inf));
            if (d[t]>=inf) {
                assert(!got.infinite[t] && got.count[t]==0);
                continue;
            }
            assert(*got.paths.dist[t]==d[t]);
            bool infinite=false;
            for (int u=0;u<n;++u) if (dc[s][u]>=0 && dc[u][t]>=0)
                for (int v:adj[u]) if (dc[v][u]>=0) infinite=true;
            assert(got.infinite[t]==infinite);
            if (infinite) { assert(got.count[t]==0); continue; }
            auto enumerate=[&](auto&& self,int u)->std::uint64_t {
                if (u==t) return 1;
                std::uint64_t x=0;
                for (int v:adj[u]) if (dc[v][t]>=0) x+=self(self,v);
                return x;
            };
            assert(got.count[t]==enumerate(enumerate,s)%mod);
        }
    }
    {
        WeightedDigraph g(131);
        for (int v=0;v<130;++v) g[v]={{v+1,0},{v+1,0}};
        assert(count_shortest_walks(g,0,std::numeric_limits<std::uint64_t>::max()).count.back()==4);
        g[19].push_back({19,0});
        const auto a=count_shortest_walks(g,0,1);
        for (int v=0;v<131;++v) assert(a.infinite[v]==(v>=19) && a.count[v]==0);
    }
    for (int rep=0;rep<1350;++rep) {
        const int n=1+r(8),k=1+r(6),s=r(n),initial=r(k),t=r(n);
        std::vector<std::vector<ProductPathArc>> g(n);
        for (int m=r(40);m--; ) { int a=r(n),b=r(n); g[a].push_back({b,r(15),r(6)}); }
        std::vector<std::vector<int>> trans(k,std::vector<int>(6));
        std::vector<bool> accept(k);
        for (int i=0;i<k;++i) {
            accept[i]=bool(r(2));
            for (int& j:trans[i]) j=r(k+1)-1;
        }
        auto step=[&](int x,int label){return trans[x][label];};
        const auto got=product_shortest_path(g,k,s,initial,t,step,[&](int x){return bool(accept[x]);});
        constexpr int inf=1000000;
        std::vector<int> d(n*k,inf); d[s*k+initial]=0;
        for (int i=0;i<n*k;++i) {
            const auto prev=d;
            for (int u=0;u<n;++u) for (int x=0;x<k;++x) for (auto [v,c,label]:g[u]) {
                const int y=step(x,label);
                if (y!=-1) d[v*k+y]=std::min(d[v*k+y],prev[u*k+x]+int(c));
            }
        }
        int best=inf;
        for (int i=0;i<k;++i) if (accept[i]) best=std::min(best,d[t*k+i]);
        assert(bool(got)==(best<inf));
        if (!got) continue;
        assert(got->distance==best && got->vertices.front()==s && got->vertices.back()==t);
        assert(got->states.front()==initial && accept[got->states.back()]);
        assert(got->vertices.size()==got->states.size() && got->vertices.size()==got->edge_slots.size()+1);
        int sum=0;
        for (std::size_t i=0;i<got->edge_slots.size();++i) {
            auto [v,w,a]=g[got->vertices[i]].at(got->edge_slots[i]);
            assert(v==got->vertices[i+1] && step(got->states[i],a)==got->states[i+1]);
            sum+=int(w);
        }
        assert(sum==best);
    }
    for (int rep=0;rep<950;++rep) {
        const int n=1+r(55);
        std::vector<P> es;
        std::vector<std::vector<int>> g(n);
        for (int v=1;v<n;++v) if (r(7)) {
            const int p=r(v);
            es.emplace_back(p,v); g[p].push_back(v); g[v].push_back(p);
        }
        const auto d=distances(g);
        NearestActiveTreeVertex tree(n,es);
        std::vector<bool> active(n);
        for (int j=0;j<70;++j) {
            const int v=r(n),u=r(n);
            const bool value=r(2);
            assert(tree.set_active(v,value)==(active[v]!=value)); active[v]=value;
            assert(tree.active(v)==value);
            int w=-1;
            for (int i=0;i<n;++i) if (active[i] && d[u][i]>=0 &&
                                          (w<0 || P{d[u][i],i}<P{d[u][w],w})) w=i;
            const auto got=tree.nearest(u);
            assert(bool(got)==(w>=0));
            if (got) assert(got->vertex==w && got->distance==d[u][w]);
        }
    }
    {
        const int n=200000;
        std::vector<std::vector<int>> path(n);
        for (int v=1;v<n;++v) path[v-1].push_back(v);
        std::vector<P> q;
        for (int i=0;i<512;++i) { q.emplace_back(i,n-i-1); q.emplace_back(n-i-1,i); }
        const auto got=directed_reachability_batch(path,q);
        for (int i=0;i<int(q.size());++i) assert(got[i]==(i%2==0));
    }
}
