#include "../daily/graph/DisjointDirectedPaths.hpp"
#include "../daily/graph/GraphGameRetrograde.hpp"
#include "../daily/graph/TournamentHamiltonian.hpp"
#include "../daily/tree/AncestorClosedKnapsack.hpp"
#include "../daily/tree/OfflineTreePathMo.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using P=std::pair<int,int>;

int main() {
    std::mt19937 rng(777829);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1500;++rep) {
        const int n=2+r(6),m=r(13),s=0,t=n-1;
        std::vector<P> es;
        for (int i=0;i<m;++i) es.emplace_back(r(n),r(n));
        std::vector<P> resources;
        auto dfs=[&](auto&& self,int u,int vm,int em)->void {
            if (u==t) { resources.emplace_back(vm ^ (1<<s) ^ (1<<t),em); return; }
            for (int i=0;i<m;++i) if (es[i].first==u && !(vm&(1<<es[i].second)))
                self(self,es[i].second,vm|(1<<es[i].second),em|(1<<i));
        };
        dfs(dfs,s,1<<s,0);
        for (bool split:{false,true}) {
            auto pack=[&](auto&& self,int i,int vm,int em)->int {
                if (i==int(resources.size())) return 0;
                const auto [v,e]=resources[i];
                const int no=self(self,i+1,vm,em);
                return ((split && (v&vm)) || (em&e)) ? no : std::max(no,1+self(self,i+1,vm|v,em|e));
            };
            const int optimal=pack(pack,0,0,0);
            const auto got=maximum_disjoint_directed_paths(n,es,s,t,split?PathDisjointness::internal_vertex:PathDisjointness::edge);
            assert(int(got.paths.size())==optimal);
            int vm=0,em=0;
            for (const auto& p:got.paths) {
                assert(p.vertices.front()==s && p.vertices.back()==t && p.vertices.size()==p.edge_ids.size()+1);
                int actual=1<<s;
                for (std::size_t i=0;i<p.edge_ids.size();++i) {
                    const auto id=p.edge_ids[i];
                    assert((es[id]==P{p.vertices[i],p.vertices[i+1]}));
                    assert(!(em&(1<<id))); em|=1<<id;
                    const int bit=1<<p.vertices[i+1];
                    assert(!(actual&bit)); actual|=bit;
                }
                if (split) {
                    actual^=(1<<s)|(1<<t);
                    assert(!(actual&vm)); vm|=actual;
                }
            }
            assert(int(got.cut_vertices.size()+got.cut_edges.size())==optimal);
            int cut_v=0,cut_e=0;
            for (int v:got.cut_vertices) cut_v|=1<<v;
            for (auto e:got.cut_edges) cut_e|=1<<e;
            for (auto [v,e]:resources) assert((v&cut_v) || (e&cut_e));
        }
    }
    for (int rep=0;rep<1300;++rep) {
        const int n=1+r(22);
        std::vector<std::vector<int>> g(n);
        for (int m=r(90);m--; ) { int u=r(n),v=r(n);g[u].push_back(v); }
        const auto got=solve_graph_game(g);
        using O=GraphGameOutcome;
        std::vector<O> out(n,O::draw);
        for (int pass=0;pass<=n;++pass) {
            const auto before=out;
            for (int u=0;u<n;++u) {
                bool win=false,lose=true;
                for (int v:g[u]) { win|=before[v]==O::lose;lose&=before[v]==O::win; }
                if (win) out[u]=O::win;
                else if (lose) out[u]=O::lose;
            }
        }
        const int inf=100000;
        std::vector<int> len(n,inf);
        for (int pass=0;pass<=2*n;++pass) {
            const auto before=len;
            for (int u=0;u<n;++u) {
                if (out[u]==O::lose) {
                    int best=0; for (int v:g[u]) best=std::max(best,std::min(inf,before[v]+1));
                    len[u]=best;
                } else if (out[u]==O::win) {
                    for (int v:g[u]) if (out[v]==O::lose) len[u]=std::min(len[u],before[v]+1);
                }
            }
        }
        for (int u=0;u<n;++u) {
            assert(got[u].outcome==out[u] && got[u].plies==(out[u]==O::draw ? -1 : len[u]));
            if (g[u].empty()) assert(got[u].next==-1);
            else {
                const int v=got[u].next;
                assert(std::find(g[u].begin(),g[u].end(),v)!=g[u].end());
                if (out[u]==O::draw) assert(out[v]==O::draw);
                else assert(out[v]!=out[u] && len[v]+1==len[u]);
            }
        }
    }
    for (int rep=0;rep<1350;++rep) {
        const int n=1+r(55);
        std::vector<std::vector<int>> g(n);
        std::vector<P> edges,qs;
        for (int u=1;u<n;++u) if (r(6)) {
            int v=r(u);edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);
        }
        for (int i=0;i<70;++i) qs.emplace_back(r(n),r(n));
        std::set<int> active;
        std::vector<bool> answered(qs.size());
        auto add=[&](int u){ assert(active.insert(u).second); };
        auto remove=[&](int u){ assert(active.erase(u)==1); };
        run_offline_tree_path_mo(n,edges,qs,add,remove,[&](std::size_t i,bool connected){
            assert(!answered[i]); answered[i]=true;
            const auto [a,b]=qs[i];
            std::vector<int> parent(n,-2),todo{a}; parent[a]=-1;
            for (std::size_t j=0;j<todo.size();++j)
                for (int u:g[todo[j]]) if (parent[u]==-2) { parent[u]=todo[j];todo.push_back(u); }
            assert(connected==(parent[b]!=-2));
            std::set<int> expected;
            if (connected) for (int v=b;v!=-1;v=parent[v]) expected.insert(v);
            assert(expected==active);
        });
        assert(active.empty() && std::all_of(answered.begin(),answered.end(),[](bool x){return x;}));
    }
    for (int rep=0;rep<1350;++rep) {
        const int n=r(12);
        const std::size_t cap=15;
        std::vector<int> p(n); std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);
        std::vector<PrerequisiteItem> items(n);
        for (int j=0;j<n;++j) items[p[j]]={j && r(6) ? p[r(j)] : -1,std::size_t(r(7)),r(27)-13};
        std::vector<std::optional<std::int64_t>> best(cap+1);
        for (int mask=0;mask<(1<<n);++mask) {
            std::size_t w=0; std::int64_t v=0; bool valid=true;
            for (int i=0;i<n;++i) if (mask&(1<<i)) {
                const auto item=items[i];
                if (item.parent!=-1 && !(mask&(1<<item.parent))) valid=false;
                w+=item.weight; v+=item.value;
            }
            if (valid && w<=cap && (!best[w] || v>*best[w])) best[w]=v;
        }
        AncestorClosedKnapsack dp(items,cap);
        std::int64_t prefix=0;
        for (std::size_t w=0;w<=cap;++w) {
            const auto got=dp.exact(w);
            assert(bool(got)==bool(best[w]) && dp.exact_value(w)==best[w]);
            if (got) {
                std::size_t weight=0; std::int64_t value=0;
                std::vector<bool> seen(n);
                for (int u:got->vertices) { assert(!seen[u]);seen[u]=true;weight+=items[u].weight;value+=items[u].value; }
                for (int u:got->vertices) assert(items[u].parent==-1 || seen[items[u].parent]);
                assert(weight==w && value==*best[w] && got->value==value);
                prefix=std::max(prefix,value);
            }
            assert(dp.best_at_most(w).value==prefix);
        }
    }
    for (int n=0;n<=6;++n) for (unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask) {
        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));
        int id=0;
        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v,++id) {
            adj[u][v]=bool(mask&(1u<<id)); adj[v][u]=!adj[u][v];
        }
        auto beats=[&](int u,int v){return bool(adj[u][v]);};
        auto valid=[&](const auto& order,bool cycle) {
            assert(int(order.size())==n && int(std::set<int>(order.begin(),order.end()).size())==n);
            for (int i=1;i<n;++i) assert(beats(order[i-1],order[i]));
            if (cycle) assert(beats(order.back(),order.front()));
        };
        valid(tournament_hamiltonian_path(n,beats),false);
        auto closure=adj;
        for (int v=0;v<n;++v) closure[v][v]=true;
        for (int k=0;k<n;++k) for (int u=0;u<n;++u) for (int v=0;v<n;++v)
            if (closure[u][k] && closure[k][v]) closure[u][v]=true;
        bool strong=n>=3;
        for (const auto& row:closure) strong&=std::all_of(row.begin(),row.end(),[](bool x){return x;});
        const auto c=tournament_hamiltonian_cycle(n,beats);
        assert(bool(c)==strong);
        if (c) valid(*c,true);
    }
}
