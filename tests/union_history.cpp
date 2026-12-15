#include "../daily/data-structure/UnionHistory.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>

using eez::daily::UnionHistory;
using Edges=std::vector<std::pair<int,int>>;

int main() {
    std::mt19937 rng(87281);
    for(int t=0;t<1500;++t) {
        const int n=rng()%13,m=n?rng()%25:0;
        Edges edges(m);
        for(auto& [a,b]:edges) { a=rng()%n; b=rng()%n; }
        UnionHistory h(n,edges);
        std::vector<std::vector<std::optional<int>>> first(
            n,std::vector<std::optional<int>>(n));
        for(int prefix=0;prefix<=m;++prefix) {
            std::vector<std::vector<int>> g(n);
            for(int i=0;i<prefix;++i) {
                auto [u,v]=edges[i];
                g[u].push_back(v); g[v].push_back(u);
            }
            for(int s=0;s<n;++s) {
                std::vector<bool> seen(n,false);
                std::queue<int> q;
                q.push(s); seen[s]=true;
                while(!q.empty()) {
                    int v=q.front(); q.pop();
                    for(int u:g[v]) if(!seen[u]) { seen[u]=true; q.push(u); }
                }
                assert(h.component_size(s,prefix)==std::count(seen.begin(),seen.end(),true));
                for(int v=0;v<n;++v) {
                    if(seen[v] && !first[s][v]) first[s][v]=prefix;
                    assert((h.component(s,prefix)==h.component(v,prefix))==seen[v]);
                }
            }
        }
        for(int s=0;s<n;++s) for(int v=0;v<n;++v)
            assert(h.first_connected(s,v)==first[s][v]);
    }
    Edges deep;
    for(int i=1;i<100000;++i) deep.emplace_back(0,i);
    UnionHistory h(100000,deep);
    assert(h.first_connected(99999,99998)==99999);
    assert(h.first_connected(0,0)==0);
    assert(h.component_size(0,77777)==77778);
    assert(h.component_size(99999,99998)==1);
    bool rejected=false;
    try { h.component(0,-1); } catch(const std::out_of_range&) { rejected=true; }
    assert(rejected);
}
