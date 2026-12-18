#include "../daily/graph/BellmanFord.hpp"
#include "../daily/graph/BoundedFlow.hpp"
#include "../daily/graph/JohnsonShortestPaths.hpp"
#include "../daily/graph/KCoreDecomposition.hpp"
#include "../daily/tree/TreePathDifference.hpp"
#include "../daily/tree/TreePathLift.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <string>

namespace {
using namespace eez::daily;
using ll=long long;
using E=std::pair<int,int>;
std::mt19937 rng(19408001);
int pick(int n) { return int(rng()%n); }

void bounded() {
    for (int z=0;z<2600;++z) {
        int n=2+pick(5),m=pick(8);
        std::vector<BoundedFlowEdge> es;
        std::vector<ll> want(n),cur(n);
        for (int i=0;i<m;++i) {
            int u=pick(n),v=pick(n),x=pick(3),y=x+pick(3);
            es.push_back({u,v,x,y});
            if (z%3==0) {
                auto f=x+pick(y-x+1);
                want[u]+=f; want[v]-=f;
            }
        }
        if (z%3==1) {
            for (auto& v:want) v=pick(9)-4;
            want.back()-=std::accumulate(want.begin(),want.end(),0LL);
        }
        if (z%3==2) { want[0]=pick(6); want.back()=-want[0]; }
        auto brute=[&](auto&& self,int i)->bool {
            if (i==m) return cur==want;
            auto [u,v,a,b]=es[i];
            for (ll f=a;f<=b;++f) {
                cur[u]+=f; cur[v]-=f;
                if (self(self,i+1)) return true;
                cur[u]-=f; cur[v]+=f;
            }
            return false;
        };
        bool possible=brute(brute,0);
        auto ans=z%3==2 ? bounded_flow(n,es,0,n-1,want[0]):bounded_circulation(n,es,want);
        assert(bool(ans)==possible);
        if (!ans) continue;
        std::fill(cur.begin(),cur.end(),0);
        assert(ans->size()==es.size());
        for (int i=0;i<m;++i) {
            auto [u,v,a,b]=es[i];
            assert(a<=(*ans)[i] && (*ans)[i]<=b);
            cur[u]+=(*ans)[i]; cur[v]-=(*ans)[i];
        }
        assert(cur==want);
    }
    constexpr ll max=std::numeric_limits<ll>::max();
    std::vector<BoundedFlowEdge> huge{{0,1,max,max}};
    auto ans=bounded_flow(2,huge,0,1,max);
    assert(ans && (*ans)[0]==max && !bounded_circulation(2,huge));
    assert(bounded_circulation(0,{})->empty());
}
void core() {
    for (int z=0;z<2000;++z) {
        int n=pick(22), m=n>=2 ? pick(55):0;
        std::vector<E> es;
        std::vector<int> d(n);
        for (int i=0;i<m;++i) {
            int u=pick(n),v=pick(n-1);
            v+=v>=u;
            es.emplace_back(u,v); ++d[u]; ++d[v];
        }
        std::vector<int> want(n), pos(n,-1);
        for (int k=1;k<=m;++k) {
            auto degree=d;
            bool change;
            do {
                change=false;
                for (int u=0;u<n;++u) if (degree[u]>=0 && degree[u]<k) {
                    change=true; degree[u]=-1;
                    for (auto [a,b]:es) {
                        if (a==u && degree[b]>=0) --degree[b];
                        if (b==u && degree[a]>=0) --degree[a];
                    }
                }
            } while (change);
            for (int u=0;u<n;++u) if (degree[u]>=0) want[u]=k;
        }
        auto r=k_core_decomposition(n,es);
        assert(r.core==want);
        assert(r.degeneracy==(n ? *std::max_element(want.begin(),want.end()):0));
        for (int i=0;i<n;++i) { int u=r.order[i]; assert(pos[u]<0); pos[u]=i; }
        std::vector<int> later(n);
        for (auto [u,v]:es) { if (pos[v]<pos[u]) std::swap(u,v); ++later[u]; }
        for (int u=0;u<n;++u) {
            assert(later[u]<=r.core[u]);
            if (pos[u]>0) assert(r.core[u]>=r.core[r.order[pos[u]-1]]);
        }
    }
}
void johnson() {
    for (int z=0;z<1600;++z) {
        int n=1+pick(15),m=pick(60);
        std::vector<int> h(n);
        for (auto& x:h) x=pick(41)-20;
        std::vector<JohnsonShortestPaths::Edge> es;
        std::vector<BellmanFordEdge> bs;
        for (int i=0;i<m;++i) {
            int u=pick(n),v=pick(n),w=pick(5)+h[v]-h[u];
            es.push_back({u,v,w}); bs.push_back({u,v,w});
        }
        JohnsonShortestPaths p(n,es);
        for (int s=0;s<n;++s) {
            auto a=p.from(s);
            auto b=bellman_ford(n,bs,s);
            for (int t=0;t<n;++t) {
                if (b.state[t]==BellmanFordResult::State::unreachable) {
                    assert(!a.distance[t] && a.edge_path(t).empty()); continue;
                }
                assert(a.distance[t]==b.distance[t]);
                auto path=a.edge_path(t);
                assert(path.size()<std::size_t(n));
                ll cost=0; int u=s;
                for (auto i:path) {
                    auto [v,w,x]=es[i];
                    assert(v==u); u=w; cost+=x;
                }
                assert(u==t && cost==b.distance[t]);
            }
        }
    }
    {
        const std::vector<JohnsonShortestPaths::Edge> es{{0,1,2},{2,3,-4},{3,2,3}};
        try { JohnsonShortestPaths p(4,es); assert(false); } catch (const std::invalid_argument&) {}
    }
    {
        constexpr ll max=std::numeric_limits<ll>::max();
        constexpr ll min=std::numeric_limits<ll>::min();
        std::vector<JohnsonShortestPaths::Edge> extremes{{0,1,min},{1,2,max}};
        JohnsonShortestPaths wide(3,extremes);
        assert(wide.from(0).distance[1]==min);
        assert(wide.from(0).distance[2]==-1);
        assert(wide.from(1).distance[2]==max);
        assert(wide.from(1).distance[1]==0);
        std::vector<JohnsonShortestPaths::Edge> es{{0,1,max}};
        assert(JohnsonShortestPaths(2,es).from(0).distance[1]==max);
        es.push_back({1,2,1});
        try { JohnsonShortestPaths(3,es).from(0); assert(false); } catch (const std::overflow_error&) {}
    }
}
void tree() {
    auto op=[](const std::string& a,const std::string& b) { return a+b; };
    using Lift=TreePathLift<std::string,decltype(op)>;
    for (int z=0;z<1400;++z) {
        int n=1+pick(42);
        std::vector<E> edges;
        std::vector<Lift::Edge> fold_edges;
        struct Arc { int to, id; char label; };
        std::vector<std::vector<Arc>> g(n);
        const bool connected=z%2==0;
        for (int u=1;u<n;++u) if (connected || pick(4)!=0) {
            int v=pick(u);
            auto a=char('a'+pick(26)), b=char('A'+pick(26));
            int id=int(edges.size());
            edges.emplace_back(u,v);
            fold_edges.push_back({u,v,std::string(1,a),std::string(1,b)});
            g[u].push_back({v,id,a}); g[v].push_back({u,id,b});
        }
        std::vector<int> pref(n);
        std::iota(pref.rbegin(),pref.rend(),0);
        Lift f(n,fold_edges,"",op,pref);
        std::vector<int> root(n,-1),par(n,-1),depth(n);
        for (int s:pref) if (root[s]<0) {
            std::vector<int> q{s};
            root[s]=s;
            for (std::size_t i=0;i<q.size();++i) for (auto a:g[q[i]]) if (root[a.to]<0) {
                root[a.to]=s; par[a.to]=q[i]; depth[a.to]=depth[q[i]]+1; q.push_back(a.to);
            }
        }
        for (int u=0;u<n;++u) {
            assert(f.root(u)==root[u] && f.depth(u)==depth[u]);
            for (int k=0,v=u;k<=depth[u]+1;++k,v=v<0?-1:par[v]) assert(f.ancestor(u,k)==v);
        }
        std::optional<TreePathDifference<ll>> d;
        if (connected) d.emplace(n,edges,pick(n));
        std::vector<ll> vertex(n),edge(edges.size());
        for (int i=0;i<62;++i) {
            int a=pick(n),b=pick(n);
            std::vector<int> q{a},p(n,-1),id(n);
            std::vector<char> label(n);
            p[a]=a;
            for (std::size_t j=0;j<q.size();++j) for (auto arc:g[q[j]]) if (p[arc.to]<0) {
                p[arc.to]=q[j]; id[arc.to]=arc.id; label[arc.to]=arc.label; q.push_back(arc.to);
            }
            if (p[b]<0) {
                assert(f.lca(a,b)==-1 && !f.fold(a,b) && f.kth_on_path(a,b,0)==-1);
                continue;
            }
            std::vector<int> walk;
            std::string str;
            ll x=pick(27)-13,y=pick(27)-13;
            for (int u=b;u!=a;u=p[u]) {
                walk.push_back(u); str.push_back(label[u]);
                vertex[u]+=x; edge[id[u]]+=y;
            }
            vertex[a]+=x; walk.push_back(a);
            std::reverse(walk.begin(),walk.end()); std::reverse(str.begin(),str.end());
            assert(f.fold(a,b)==str);
            int w=*std::min_element(walk.begin(),walk.end(),[&](int u,int v) { return depth[u]<depth[v]; });
            assert(f.lca(a,b)==w);
            int count=int(std::find(walk.begin(),walk.end(),w)-walk.begin());
            assert(f.fold_up(a,count)==str.substr(0,count));
            assert(!f.fold_up(a,depth[a]+1));
            for (std::size_t j=0;j<walk.size();++j) assert(f.kth_on_path(a,b,int(j))==walk[j]);
            assert(f.kth_on_path(a,b,int(walk.size()))==-1);
            if (d) {
                d->add_vertices(a,b,x); d->add_edges(a,b,y);
                if (i%23==0) assert(d->vertex_values()==vertex && d->edge_values()==edge);
            }
        }
        if (d) assert(d->vertex_values()==vertex && d->edge_values()==edge);
    }
    const std::vector<Lift::Edge> parallel{{0,1,"a","b"},{0,1,"x","y"}};
    try { Lift(2,parallel,"",op); assert(false); } catch (const std::invalid_argument&) {}
    assert(TreePathDifference<ll>(0,{}).edge_values().empty());
    TreePathDifference<ll> lone(1,{});
    lone.add_vertices(0,0,std::numeric_limits<ll>::max());
    lone.add_edges(0,0,std::numeric_limits<ll>::min());
    assert(lone.vertex_values()[0]==std::numeric_limits<ll>::max() && lone.edge_values().empty());
}
}
int main() { bounded(); core(); johnson(); tree(); }
