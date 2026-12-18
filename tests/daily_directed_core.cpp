#include "../daily/graph/StronglyConnectedComponents.hpp"
#include "../daily/graph/FunctionalGraph.hpp"
#include "../daily/graph/TopologicalSort.hpp"
#include "../daily/graph/ShortestPath.hpp"
#include "../daily/logic/TwoSat.hpp"
#include <cassert>
#include <functional>
#include <numeric>
#include <random>
#include <set>

using namespace eez::daily;
using Rows = std::vector<std::vector<int>>;
std::mt19937 rng(168072968);

void directed() {
    for (int tc=0;tc<1700;++tc) {
        int n=rng()%8;
        Rows g(n), reach(n,std::vector<int>(n));
        for (int i=0;i<n;++i) {
            reach[i][i]=1;
            for (int j=0;j<n;++j) if (rng()%6==0) {
                g[i].push_back(j); if (rng()%3==0) g[i].push_back(j);
                reach[i][j]=1;
            }
        }
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            reach[i][j]|=reach[i][k]&reach[k][j];
        auto r=strongly_connected_components(g); auto ids=scc_ids(g);
        assert(ids.id==r.id && ids.count==int(r.groups.size()));
        std::set<std::pair<int,int>> edges;
        for (int i=0;i<n;++i) {
            for (int j=0;j<n;++j) assert((r.id[i]==r.id[j])==(reach[i][j]&&reach[j][i]));
            for (int j:g[i]) if (r.id[i]!=r.id[j]) {
                assert(r.id[i]<r.id[j]); edges.emplace(r.id[i],r.id[j]);
            }
        }
        std::vector<int> seen(n);
        for(int c=0;c<ids.count;++c) {
            for (int v:r.groups[c]) { assert(r.id[v]==c); ++seen[v]; }
            for (int d:r.dag[c]) assert(edges.erase({c,d})==1);
        }
        assert(std::all_of(seen.begin(),seen.end(),[](int x){return x==1;})&&edges.empty());
        std::vector<int> p(n),first; std::iota(p.begin(),p.end(),0); int count=0;
        auto legal=[&](const std::vector<int>& seq) {
            std::vector<int> available(n);
            for (int v:seq) {
                if (available[v]) return false;
                for(int i=0;i<n;++i) if (!available[i] && std::find(g[i].begin(),g[i].end(),v)!=g[i].end()) return false;
                available[v]=1;
            }
            return true;
        };
        // Enumerate permutations by independently checking the positions of each edge.
        do {
            std::vector<int> pos(n);
            for(int i=0;i<n;++i) pos[p[i]]=i;
            bool ok=true;
            for(int i=0;i<n && ok;++i) for(int j:g[i]) if(pos[i]>=pos[j]) {ok=false;break;}
            if(ok) {if(++count==1) first=p; else break;}
        } while(std::next_permutation(p.begin(),p.end()));
        for (bool lex:{false,true}) {
            auto t=topological_sort(g,lex);
            assert(t.acyclic()==(count>0) && t.unique==(count==1) && legal(t.order));
            if (count) assert(int(t.order.size())==n && (!lex || t.order==first));
            else {
                assert(int(t.order.size())<n);
                std::set<int> vs(t.cycle.begin(),t.cycle.end()); assert(vs.size()==t.cycle.size());
                for(std::size_t i=0;i<t.cycle.size();++i) {
                    auto& row=g[t.cycle[i]]; int w=t.cycle[(i+1)%t.cycle.size()];
                    assert(std::find(row.begin(),row.end(),w)!=row.end());
                }
            }
        }
    }
}

void functional() {
    assert(FunctionalGraph(std::vector<int>{}).cycle_count()==0);
    for(int n=1;n<=5;++n) {
        int total=1;for(int i=0;i<n;++i) total*=n;
        for(int mask=0;mask<total;++mask) {
            int code=mask; std::vector<int> nx(n);
            for(int& x:nx) { x=code%n; code/=n; }
            FunctionalGraph f(nx); std::vector<int> cyclic(n);
            for(int id=0;id<f.cycle_count();++id) {
                auto c=f.cycle(id); assert(!c.empty());
                for(std::size_t i=0;i<c.size();++i) {
                    assert(nx[c[i]]==c[(i+1)%c.size()] && f.cycle_id(c[i])==id);
                    assert(!cyclic[c[i]]++);
                }
            }
            for(int v=0;v<n;++v) {
                std::vector<int> pos(n,-1), walk;
                int w=v;while(pos[w]<0) {pos[w]=int(walk.size());walk.push_back(w);w=nx[w];}
                int tail=pos[w], period=int(walk.size())-tail;
                assert(f.depth(v)==tail && f.entry(v)==w && cyclic[v]==(tail==0));
                assert(f.cycle_id(w)==f.cycle_id(v) && int(f.cycle(f.cycle_id(v)).size())==period);
                for(int u=0;u<n;++u) assert(f.distance(v,u)==pos[u]);
                auto jump=[&](std::uint64_t k){return k<walk.size()?walk[k]:walk[tail+(k-tail)%period];};
                for(std::uint64_t k:std::vector<std::uint64_t>{0,1,2,3,5,9,17,rng(),UINT64_MAX})
                    assert(f.jump(v,k)==jump(k));
            }
        }
    }
}

void sat() {
    for (int tc=0;tc<2500;++tc) {
        int n=1+rng()%7; TwoSat t(n); std::vector<std::pair<int,int>> cs;
        auto ok=[&](int mask){
            auto value=[&](int a){return ((mask>>(a/2))&1)==(a&1);};
            for(auto [a,b]:cs) if (!value(a)&&!value(b)) return false;
            return true;
        };
        for(int step=0;step<12;++step) {
            int a=rng()%(2*n),b=rng()%(2*n);
            switch(rng()%4) {
            case 0: t.either(a,b);cs.emplace_back(a,b);break;
            case 1: t.implies(a,b);cs.emplace_back(a^1,b);break;
            case 2: t.exclusive_or(a,b);cs.emplace_back(a,b);cs.emplace_back(a^1,b^1);break;
            default:t.force(a);cs.emplace_back(a,a);
            }
            bool possible=false;for(int mask=0;mask<(1<<n);++mask) possible |= ok(mask);
            auto m=t.solve();assert(bool(m)==possible);
            if(m) {int mask=0;for(int i=0;i<n;++i) if((*m)[i]) mask|=1<<i; assert(ok(mask));}
        }
    }
    assert(TwoSat(0).solve().value().empty());
}

void paths() {
    using I=std::int64_t; constexpr I INF=999999999999LL, M=INT64_MAX;
    for(int tc=0;tc<2000;++tc) {
        int n=1+rng()%14;bool binary=tc%2;
        WeightedDigraph g(n);std::vector<std::vector<I>> d(n,std::vector<I>(n,INF));
        for(int i=0;i<n;++i) d[i][i]=0;
        for(int j=int(rng()%(n*n+1));j--;) {
            int a=rng()%n,b=rng()%n;I w=rng()%(binary?2:36);
            g[a].push_back({b,w}); d[a][b]=std::min(d[a][b],w);
        }
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        std::vector<int> sources(rng()%(n+2));
        for(int& s:sources) s=rng()%n;
        Rows unweighted(n); std::vector<std::vector<I>> hops(n,std::vector<I>(n,INF));
        for (int i=0;i<n;++i) {
            for (auto e:g[i]) { unweighted[i].push_back(e.to); hops[i][e.to]=1; }
            hops[i][i]=0;
        }
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            hops[i][j]=std::min(hops[i][j],hops[i][k]+hops[k][j]);
        auto b=bfs(unweighted,sources);
        for(int v=0;v<n;++v) {
            I h=INF; for(int s:sources) h=std::min(h,hops[s][v]);
            assert(b.dist[v].value_or(INF)==h);
            auto p=b.path(v);
            if(h==INF) assert(p.empty());
            else {
                assert(I(p.size())==h+1 && p.back()==v && std::find(sources.begin(),sources.end(),p.front())!=sources.end());
                for(std::size_t j=1;j<p.size();++j) {
                    auto& row=unweighted[p[j-1]];
                    assert(std::find(row.begin(),row.end(),p[j])!=row.end());
                }
            }
        }
        auto r=binary?zero_one_bfs(g,sources):dijkstra(g,sources);
        for(int v=0;v<n;++v) {
            I best=INF;for(int s:sources) best=std::min(best,d[s][v]);
            assert(r.dist[v].value_or(INF)==best);
            auto p=r.path(v);if(best==INF){assert(p.empty());continue;}
            assert(!p.empty() && int(p.size())<=n && p.back()==v);
            assert(std::find(sources.begin(),sources.end(),p.front())!=sources.end());
            for(std::size_t i=1;i<p.size();++i) {
                bool edge=false;for(auto [w,c]:g[p[i-1]]) edge |= w==p[i] && *r.dist[w]==*r.dist[p[i-1]]+c;
                assert(edge);
            }
        }
    }
    WeightedDigraph g(5);g[0]={{1,M},{3,1}};g[1]={{2,1},{4,0}};g[3]={{2,2}};
    auto r=dijkstra(g,0);assert(r.dist[1]==M&&r.dist[4]==M&&r.dist[2]==3);
    g[3].clear();assert(!dijkstra(g,0).dist[2]);
}

int main() {
    directed();functional();sat();paths();
    // A recursive DFS over this chain would typically exhaust its stack.
    int n=200000; Rows g(n);std::vector<int> f(n,n-1);
    for(int i=0;i<n-1;++i) {g[i].push_back(i+1);f[i]=i+1;}
    assert(scc_ids(g).count==n && topological_sort(g).unique);
    FunctionalGraph fg(f); assert(fg.distance(0,n-1)==n-1 && fg.jump(0,UINT64_MAX)==n-1);
}
