#include "../daily/graph/DirectedStrongBridges.hpp"
#include <cassert>
#include <cstddef>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(746928);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<4900;++it) {
        const int n=1+r(9),m=r(30);
        std::vector<std::pair<int,int>> edges;
        for(int i=0;i<m;++i) edges.emplace_back(r(n),r(n));
        auto reachable=[&](int src,int removed) {
            std::vector<bool> seen(n);
            std::vector<int> q{src};seen[src]=true;
            for(std::size_t i=0;i<q.size();++i) for(int e=0;e<m;++e) {
                auto [u,v]=edges[e];
                if(e!=removed && u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}
            }
            return seen;
        };
        std::vector<std::vector<bool>> old(n);
        for(int u=0;u<n;++u) old[u]=reachable(u,-1);
        const auto got=directed_strong_bridges(n,edges);
        std::size_t i=0;
        for(int e=0;e<m;++e) {
            bool split=false;
            std::vector<std::vector<bool>> next(n);
            for(int u=0;u<n;++u) next[u]=reachable(u,e);
            for(int u=0;u<n;++u) for(int v=0;v<n;++v)
                if(old[u][v] && old[v][u] && (!next[u][v] || !next[v][u])) split=true;
            if(!split) continue;
            const auto [u,v]=edges[e];
            int s=0;
            while(!old[u][s] || !old[s][u]) ++s;
            assert(old[u][v] && old[v][u]);
            const auto x=got.at(i++);
            assert(x.edge==static_cast<std::size_t>(e) && x.root==s);
            assert(x.disconnects_from_root==!next[s][v] && x.disconnects_to_root==!next[u][s]);
            assert(x.disconnects_from_root || x.disconnects_to_root);
        }
        assert(i==got.size());
    }
    const std::vector<std::pair<int,int>> parallel{ {0,1}, {0,1}, {1,0}, {0,0}, {1,2} };
    const auto a=directed_strong_bridges(3,parallel);
    assert(a.size()==1 && a[0].edge==2 && !a[0].disconnects_from_root && a[0].disconnects_to_root);
    constexpr int n=165000;
    std::vector<std::pair<int,int>> cycle;
    for(int u=0;u<n;++u) cycle.emplace_back(u,(u+1)%n);
    const auto all=directed_strong_bridges(n,cycle);
    assert(all.size()==cycle.size());
    for(int u=0;u<n;++u)
        assert(all[u].disconnects_from_root==(u+1!=n) && all[u].disconnects_to_root==(u!=0));
}
