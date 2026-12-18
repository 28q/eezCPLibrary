#include "../daily/graph/DAGPathCover.hpp"
#include "../daily/graph/DAGReachability.hpp"
#include "../daily/graph/FundamentalCycles.hpp"
#include "../daily/graph/GraphDegreeRealization.hpp"
#include "../daily/graph/StableMatching.hpp"
#include <algorithm>
#include <cassert>
#include <bit>
#include <numeric>
#include <random>

namespace {
using namespace eez::daily;
using E=std::pair<int,int>;
std::mt19937 rng(489392);
int pick(int n) { return int(rng()%n); }

void dags() {
    for (int z=0;z<2000;++z) {
        int n=pick(10);
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0); std::shuffle(p.begin(),p.end(),rng);
        std::vector<E> e;
        std::vector<int> adj(n);
        for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) if (pick(3)!=0) {
            e.emplace_back(p[i],p[j]);
            if (pick(4)==0) e.push_back(e.back());
            adj[p[i]]|=1<<p[j];
        }
        std::shuffle(e.begin(),e.end(),rng);
        auto closure=[&](const std::vector<E>& edges) {
            std::vector<int> d(n);
            for (int i=0;i<n;++i) d[i]=1<<i;
            for (auto [u,v]:edges) d[u]|=1<<v;
            for (int k=0;k<n;++k) for (int i=0;i<n;++i) if (d[i]>>k&1) d[i]|=d[k];
            return d;
        };
        auto d=closure(e);
        DAGReachability r(n,e);
        for (int u=0;u<n;++u) {
            assert(r.reachable_count(u)==std::popcount(unsigned(d[u])));
            for (int v=0;v<n;++v) assert(r.reachable(u,v)==((d[u]>>v&1)!=0));
        }
        auto tr=r.reduction_edges();
        assert(closure(tr)==d);
        for (std::size_t i=0;i<tr.size();++i) {
            auto [u,v]=tr[i];
            assert(adj[u]>>v&1);
            auto shrunk=tr; shrunk.erase(shrunk.begin()+i);
            assert(!(closure(shrunk)[u]>>v&1));
        }
        auto c=minimum_dag_path_cover(n,e);
        // Enumerate possible path vertex subsets, then partition all vertices.
        std::vector<int> end(1<<n), best(1<<n,n+1);
        best[0]=0;
        for (int i=0;i<n;++i) end[1<<i]=1<<i;
        for (int m=1;m<(1<<n);++m) {
            for (int i=0;i<n;++i) if (end[m]>>i&1)
                for (int j=0;j<n;++j) if (!(m>>j&1) && (adj[i]>>j&1))
                    end[m|(1<<j)]|=1<<j;
            for (int s=m;s;s=(s-1)&m) if ((s&(m&-m)) && end[s])
                best[m]=std::min(best[m],1+best[m^s]);
        }
        assert(int(c.paths.size())==best.back());
        std::vector<bool> seen(n);
        for (int i=0;i<int(c.paths.size());++i) {
            const auto& path=c.paths[i];
            for (std::size_t j=0;j<path.size();++j) {
                int u=path[j];
                assert(!seen[u] && c.path_of[u]==i);
                seen[u]=true;
                if (j+1<path.size()) {
                    int id=c.next_edge[u];
                    assert(id>=0 && e[id]==E(u,path[j+1]));
                } else assert(c.next_edge[u]==-1);
            }
        }
        assert(std::all_of(seen.begin(),seen.end(),[](bool x){return x;}));
    }
    std::vector<E> cycle{{0,1},{1,0}};
    try { DAGReachability(2,cycle); assert(false); } catch (const std::invalid_argument&) {}
    try { minimum_dag_path_cover(2,cycle); assert(false); } catch (const std::invalid_argument&) {}
    std::vector<E> chain;
    for (int i=1;i<1025;++i) chain.emplace_back(i-1,i);
    DAGReachability r(1025,chain);
    assert(r.reachable(0,1024) && r.reachable_count(64)==961 && !r.reachable(64,63));
}

void cycles() {
    for (int z=0;z<1300;++z) {
        int n=1+pick(12),m=pick(13);
        std::vector<E> e;
        for (int i=0;i<m;++i) e.emplace_back(pick(n),pick(n));
        FundamentalCycles r(n,e);
        std::vector<int> uf(n);
        std::iota(uf.begin(),uf.end(),0);
        auto root=[&](int u){while (u!=uf[u]) u=uf[u]; return u;};
        int dim=m;
        for (auto [u,v]:e) { u=root(u);v=root(v); if (u!=v) { uf[u]=v; --dim; } }
        assert(int(r.basis_edges().size())==dim);
        std::vector<int> mask(m);
        for (int id=0;id<m;++id) {
            auto c=r.cycle(id);
            assert(bool(c)!=r.is_tree_edge(id));
            if (!c) continue;
            assert(c->vertices.size()==c->edges.size() && c->edges.front()==std::size_t(id));
            std::vector<bool> seen(n);
            for (std::size_t i=0;i<c->edges.size();++i) {
                int u=c->vertices[i],v=c->vertices[(i+1)%c->vertices.size()];
                auto j=c->edges[i];
                assert((e[j]==E(u,v) || e[j]==E(v,u)) && !seen[u]);
                if (i!=0) assert(r.is_tree_edge(j));
                seen[u]=true; mask[id]|=1<<j;
            }
        }
        for (int w=0;w<(1<<m);++w) {
            unsigned parity=0;
            for (int i=0;i<m;++i) if (w>>i&1) parity^=(1u<<e[i].first)^(1u<<e[i].second);
            if (parity!=0) continue;
            int t=w;
            for (auto id:r.basis_edges()) if (w>>id&1) t^=mask[id];
            assert(t==0);
        }
    }
    std::vector<E> e;
    for (int i=1;i<200000;++i) e.emplace_back(i-1,i);
    e.emplace_back(0,199999);
    FundamentalCycles r(200000,e);
    assert(r.basis_edges().size()==1 && r.cycle(r.basis_edges().front())->edges.size()==200000);
}

void degree() {
    assert(realize_graph_degrees({})->empty());
    for (int n=1;n<=6;++n) {
        int num=1;
        std::vector<int> power(n);
        for (int i=0;i<n;++i) { power[i]=num; num*=n; }
        std::vector<E> all;
        for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) all.emplace_back(i,j);
        std::vector<bool> possible(num);
        for (unsigned g=0;g<(1u<<all.size());++g) {
            int code=0;
            for (std::size_t i=0;i<all.size();++i) if (g>>i&1) {
                auto [u,v]=all[i]; code+=power[u]+power[v];
            }
            possible[code]=true;
        }
        for (int code=0;code<num;++code) {
            std::vector<int> d(n),found(n);
            for (int u=0;u<n;++u) d[u]=code/power[u]%n;
            auto r=realize_graph_degrees(d);
            assert(bool(r)==possible[code]);
            if (!r) continue;
            std::vector seen(n,std::vector<bool>(n));
            for (auto [u,v]:*r) {
                assert(u!=v && !seen[u][v]);
                seen[u][v]=seen[v][u]=true; ++found[u]; ++found[v];
            }
            assert(found==d);
        }
    }
    std::vector<int> invalid{-1};
    assert(!realize_graph_degrees(invalid));
}

void stable() {
    for (int z=0;z<2500;++z) {
        int n=pick(6),m=pick(6);
        std::vector<std::vector<int>> left(n),right(m);
        auto row=[&](int count,std::vector<int>& a) {
            a.resize(count); std::iota(a.begin(),a.end(),0);
            std::shuffle(a.begin(),a.end(),rng); a.resize(pick(count+1));
        };
        for (auto& a:left) row(m,a);
        for (auto& b:right) row(n,b);
        std::vector l(n,std::vector<int>(m+1,m)),r(m,std::vector<int>(n+1,n));
        for (int i=0;i<n;++i) for (int k=0;k<int(left[i].size());++k) l[i][left[i][k]]=k;
        for (int j=0;j<m;++j) for (int k=0;k<int(right[j].size());++k) r[j][right[j][k]]=k;
        auto test=[&](const std::vector<int>& a,const std::vector<int>& b) {
            for (int i=0;i<n;++i) for (int j=0;j<m;++j)
                if (l[i][j]<l[i][a[i]<0?m:a[i]] && r[j][i]<r[j][b[j]<0?n:b[j]]) return false;
            return true;
        };
        auto s=stable_matching(left,right);
        assert(test(s.left_match,s.right_match));
        for (int u=0;u<n;++u) if (s.left_match[u]!=-1) {
            int v=s.left_match[u];
            assert(s.right_match[v]==u && l[u][v]<m && r[v][u]<n);
        }
        for (int v=0;v<m;++v) if (s.right_match[v]!=-1) assert(s.left_match[s.right_match[v]]==v);
        std::vector<int> a(n,-1),b(m,-1);
        int stable_count=0;
        auto enumerate=[&](auto&& self,int u)->void {
            if (u==n) {
                if (!test(a,b)) return;
                ++stable_count;
                for (int i=0;i<n;++i) assert(l[i][s.left_match[i]<0?m:s.left_match[i]]<=l[i][a[i]<0?m:a[i]]);
                return;
            }
            self(self,u+1);
            for (int v=0;v<m;++v) if (b[v]==-1 && l[u][v]<m && r[v][u]<n) {
                a[u]=v;b[v]=u;self(self,u+1);a[u]=b[v]=-1;
            }
        };
        enumerate(enumerate,0);
        assert(stable_count>0);
    }
    std::vector<std::vector<int>> dup{{0,0}}, r{{0}};
    try { stable_matching(dup,r); assert(false); } catch (const std::invalid_argument&) {}
    try { stable_matching(r,dup); assert(false); } catch (const std::invalid_argument&) {}
}
}
int main() { dags(); cycles(); degree(); stable(); }
