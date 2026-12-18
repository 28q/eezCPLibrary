#include "../daily/graph/BellmanFord.hpp"
#include "../daily/graph/BipartiteMatching.hpp"
#include "../daily/graph/ComplementGraph.hpp"
#include "../daily/graph/FloydWarshall.hpp"
#include "../daily/graph/GlobalMinCut.hpp"
#include "../daily/graph/MinCostFlow.hpp"
#include "../daily/tree/PruferCode.hpp"
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <functional>
#include <limits>
#include <numeric>
#include <random>

namespace {
using namespace eez::daily;
using E=std::pair<int,int>;
using ll=long long;
std::mt19937 rng(938274);
int pick(int n) { return int(rng()%n); }
constexpr ll inf=std::numeric_limits<ll>::max();

void matching() {
    for (int z=0;z<2000;++z) {
        int n=pick(8), m=pick(8), k=(n && m)?pick(30):0;
        std::vector<E> e;
        std::vector<std::vector<int>> g(n);
        for (int i=0;i<k;++i) {
            int u=pick(n), v=pick(m);
            e.emplace_back(u,v); g[u].push_back(v);
        }
        std::vector<int> states(1<<m,-1); states[0]=0;
        for (const auto& adj:g) {
            auto old=states;
            for (int mask=0;mask<(1<<m);++mask) if (old[mask]>=0)
                for (int v:adj) if (!(mask>>v&1))
                    states[mask|(1<<v)]=std::max(states[mask|(1<<v)],old[mask]+1);
        }
        int want=*std::max_element(states.begin(),states.end());
        auto b=bipartite_matching(n,m,e);
        assert(int(b.edge_ids.size())==want && int(b.left_cover.size()+b.right_cover.size())==want);
        std::vector<bool> l(n),r(m);
        for (int id:b.edge_ids) {
            auto [u,v]=e[id];
            assert(!l[u] && !r[v] && b.left_edge[u]==id && b.right_edge[v]==id);
            l[u]=r[v]=true;
        }
        for (int u=0;u<n;++u) assert(l[u]==(b.left_edge[u]>=0));
        for (int v=0;v<m;++v) assert(r[v]==(b.right_edge[v]>=0));
        l.assign(n,false); r.assign(m,false);
        for (int u:b.left_cover) l[u]=true;
        for (int v:b.right_cover) r[v]=true;
        for (auto [u,v]:e) assert(l[u] || r[v]);
    }
}
void complement() {
    for (int z=0;z<1000;++z) {
        int n=pick(15), k=n?pick(n*n+1):0;
        std::vector<E> e;
        std::vector g(n,std::vector<bool>(n,true));
        for (int v=0;v<n;++v) g[v][v]=false;
        for (int i=0;i<k;++i) {
            int u=pick(n),v=pick(n);
            e.emplace_back(u,v); g[u][v]=g[v][u]=false;
        }
        ComplementGraph c(n,e);
        auto ccs=c.components();
        std::vector<int> count(n);
        for (std::size_t i=0;i<ccs.groups.size();++i) for (int v:ccs.groups[i]) {
            ++count[v]; assert(ccs.component[v]==int(i));
        }
        for (int s=0;s<n;++s) {
            assert(count[s]==1);
            std::vector<int> d(n,-1), q{s}; d[s]=0;
            for (std::size_t i=0;i<q.size();++i) for (int v=0;v<n;++v)
                if (g[q[i]][v] && d[v]<0) { d[v]=d[q[i]]+1; q.push_back(v); }
            auto b=c.bfs(s);
            assert(b.distance==d);
            for (int v=0;v<n;++v) {
                assert((d[v]>=0)==(ccs.component[v]==ccs.component[s]));
                if (d[v]>0) assert(g[b.parent[v]][v] && d[b.parent[v]]==d[v]-1);
                else assert(b.parent[v]==-1);
            }
        }
    }
    int n=500000;
    std::vector<E> star;
    for (int u=1;u<n;++u) star.emplace_back(0,u);
    ComplementGraph c(n,star);
    assert(c.components().groups.size()==2 && c.bfs(0).distance[n-1]==-1 && c.bfs(1).distance[n-1]==1);
}
void floyd() {
    using S=FloydWarshall::State;
    using B=BellmanFordResult::State;
    for (int z=0;z<1600;++z) {
        int n=1+pick(12), k=pick(n*n+1);
        std::vector<FloydWarshall::Edge> e;
        std::vector<BellmanFordEdge> b;
        std::vector w(n,std::vector<ll>(n,inf));
        std::vector<int> potential(n);
        for (int& x:potential) x=pick(21)-10;
        for (int i=0;i<k;++i) {
            int u=pick(n),v=pick(n);
            ll c=pick(25)-((z%3)?0:10);
            if (z%4==0) c=pick(3)+potential[v]-potential[u];
            e.push_back({u,v,c}); b.push_back({u,v,c}); w[u][v]=std::min(w[u][v],c);
        }
        FloydWarshall g(n,e);
        for (int s=0;s<n;++s) {
            auto r=bellman_ford(n,b,s);
            for (int t=0;t<n;++t) {
                if (r.state[t]!=B::finite) {
                    assert(g.state(s,t)==(r.state[t]==B::unreachable?S::unreachable:S::negative_infinity));
                    assert(!g.distance(s,t) && g.path(s,t).empty());
                    continue;
                }
                assert(g.state(s,t)==S::finite && g.distance(s,t)==r.distance[t]);
                auto p=g.path(s,t);
                assert(!p.empty() && int(p.size())<=n && p.front()==s && p.back()==t);
                ll x=0;
                for (std::size_t j=1;j<p.size();++j) {
                    assert(w[p[j-1]][p[j]]!=inf); x+=w[p[j-1]][p[j]];
                }
                assert(x==r.distance[t]);
            }
        }
    }
    std::vector<FloydWarshall::Edge> dense;
    for (int u=0;u<75;++u) for (int v=0;v<75;++v) dense.push_back({u,v,-1});
    FloydWarshall g(76,dense);
    assert(g.state(74,0)==S::negative_infinity && g.state(74,75)==S::unreachable);
    assert(g.distance(75,75)==0);
    std::vector<FloydWarshall::Edge> full{{0,1,inf}};
    assert(FloydWarshall(2,full).distance(0,1)==inf);
    full.push_back({1,2,1});
    try { FloydWarshall(3,full); assert(false); } catch (const std::overflow_error&) {}
}
void cut() {
    for (int z=0;z<1500;++z) {
        int n=2+pick(9), m=pick(30);
        std::vector<GlobalCutEdge> es;
        for (int i=0;i<m;++i) es.push_back({pick(n),pick(n),pick(21)});
        ll want=inf;
        for (int mask=1;mask<(1<<n)-1;++mask) {
            ll w=0;
            for (auto [u,v,c]:es) if ((mask>>u&1)!=(mask>>v&1)) w+=c;
            want=std::min(w,want);
        }
        auto r=global_min_cut(n,es);
        assert(want==r.weight);
        int count=std::count(r.side.begin(),r.side.end(),true);
        assert(count>0 && count<n);
        ll w=0;
        for (auto [u,v,c]:es) if (r.side[u]!=r.side[v]) w+=c;
        assert(w==r.weight);
    }
    std::vector<GlobalCutEdge> full{{0,1,inf}};
    assert(global_min_cut(2,full).weight==inf);
    assert(global_min_cut(0,{}).side.empty() && !global_min_cut(1,{}).side[0]);
    full.push_back({0,1,1});
    try { global_min_cut(2,full); assert(false); } catch (const std::overflow_error&) {}
}
void costflow() {
    struct A { int u,v,c,w; };
    for (int z=0;z<1800;++z) {
        int n=2+pick(5), m=pick(9), lim=pick(6), s=0,t=n-1;
        std::vector<A> es;
        std::vector<int> p(n);
        for (auto& w:p) w=pick(13)-6;
        MinCostFlow f(n);
        for (int i=0;i<m;++i) {
            int u=pick(n),v=pick(n),c=pick(3),w=pick(8)+p[v]-p[u];
            es.push_back({u,v,c,w});
            assert(f.add_edge(u,v,c,w)==std::size_t(i));
        }
        std::vector<ll> oracle(lim+1,inf);
        std::vector<int> net(n);
        auto visit=[&](auto&& self,int i,ll cost)->void {
            if (i==m) {
                if (net[s]<0 || net[s]>lim || net[s]!=-net[t]) return;
                for (int u=1;u<t;++u) if (net[u]!=0) return;
                oracle[net[s]]=std::min(oracle[net[s]],cost); return;
            }
            auto [u,v,c,w]=es[i];
            for (int d=0;d<=c;++d) {
                net[u]+=d; net[v]-=d;
                self(self,i+1,cost+ll(d)*w);
                net[u]-=d; net[v]+=d;
            }
        };
        visit(visit,0,0);
        auto cv=f.slope(s,t,lim);
        assert(cv.front().flow==0 && cv.front().cost==0);
        ll previous=std::numeric_limits<ll>::min();
        for (std::size_t i=1;i<cv.size();++i) {
            auto [a,x]=cv[i-1]; auto [b,y]=cv[i];
            assert(a<b && (y-x)%(b-a)==0);
            ll marginal=(y-x)/(b-a);
            assert(previous<marginal); previous=marginal;
            for (ll d=a;d<=b;++d) assert(oracle[d]==x+marginal*(d-a));
        }
        for (ll d=cv.back().flow+1;d<=lim;++d) assert(oracle[d]==inf);
        ll total=0;
        for (int i=0;i<m;++i) {
            auto [u,v,c,d,w]=f.edge(i);
            assert(0<=d && d<=c);
            net[u]+=int(d); net[v]-=int(d); total+=d*w;
        }
        assert(net[s]==cv.back().flow && net[t]==-net[s] && total==cv.back().cost);
        for (int u=1;u<t;++u) assert(net[u]==0);
    }
    MinCostFlow g(6); // First unit uses 1->3; the second must reverse it.
    g.add_edge(0,1,1,0); g.add_edge(0,2,1,0);
    auto e=g.add_edge(1,3,1,-2);
    g.add_edge(1,4,1,2); g.add_edge(2,3,1,1); g.add_edge(2,4,1,50);
    g.add_edge(3,5,1,0); g.add_edge(4,5,1,0);
    auto a=g.flow(0,5,1);
    assert(a.flow==1 && a.cost==-2 && g.edge(e).flow==1);
    auto b=g.flow(0,5,1);
    assert(b.flow==1 && b.cost==5 && g.edge(e).flow==0 && g.flow(0,5,1).flow==0);
    MinCostFlow cycle(3);
    cycle.add_edge(0,1,1,0); cycle.add_edge(2,2,1,-1);
    try { cycle.flow(0,1,1); assert(false); } catch (const std::invalid_argument&) {}
    MinCostFlow exact(3);
    auto e01=exact.add_edge(0,1,1,-inf);
    auto e12=exact.add_edge(1,2,1,-1);
    auto e02=exact.add_edge(0,2,1,-3);
    auto first=exact.flow(0,2,1);
    assert(first.flow==1 && first.cost==std::numeric_limits<ll>::min());
    assert(exact.edge(e01).flow==1 && exact.edge(e12).flow==1 && exact.edge(e02).flow==0);
    auto second=exact.flow(0,2,1);
    assert(second.flow==1 && second.cost==-3 && exact.edge(e02).flow==1);
    MinCostFlow big(2);
    big.add_edge(0,1,2,inf);
    try { big.flow(0,1,2); assert(false); } catch (const std::overflow_error&) {}
}
void prufer() {
    auto normalize=[](std::vector<E> e) {
        for (auto& [u,v]:e) if (u>v) std::swap(u,v);
        std::sort(e.begin(),e.end()); return e;
    };
    for (int n=2;n<=5;++n) {
        int m=1; for (int i=0;i<n-2;++i) m*=n;
        std::vector<std::vector<E>> trees;
        for (int j=0;j<m;++j) {
            std::vector<int> code(n-2);
            int a=j; for (int& v:code) { v=a%n; a/=n; }
            auto e=decode_prufer(code);
            assert(encode_prufer(n,e)==code);
            trees.push_back(normalize(e));
        }
        std::sort(trees.begin(),trees.end());
        assert(std::adjacent_find(trees.begin(),trees.end())==trees.end());
    }
    for (int z=0;z<1000;++z) {
        int n=2+pick(100);
        std::vector<int> perm(n);
        std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        std::vector<E> e;
        std::vector g(n,std::vector<bool>(n));
        std::vector<int> deg(n);
        for (int i=1;i<n;++i) {
            int u=perm[i],v=perm[pick(i)];
            e.emplace_back(u,v); g[u][v]=g[v][u]=true; ++deg[u]; ++deg[v];
        }
        std::vector<int> want;
        for (int i=0;i<n-2;++i) {
            int u=int(std::find(deg.begin(),deg.end(),1)-deg.begin());
            int v=int(std::find(g[u].begin(),g[u].end(),true)-g[u].begin());
            want.push_back(v); --deg[u]; --deg[v]; g[u][v]=g[v][u]=false;
        }
        auto code=encode_prufer(n,e);
        assert(code==want && normalize(decode_prufer(code))==normalize(e));
    }
    std::vector<E> invalid{{0,1},{1,2},{2,0}};
    try { encode_prufer(4,invalid); assert(false); } catch (const std::invalid_argument&) {}
}
}
int main() { matching(); complement(); floyd(); cut(); costflow(); prufer(); }
