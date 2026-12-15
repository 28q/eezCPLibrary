#include "../daily/graph/DominatorTree.hpp"

#include <cassert>
#include <queue>
#include <random>

using Graph=std::vector<std::vector<int>>;
static std::vector<bool> reachable(const Graph& g,int root,int removed) {
    std::vector<bool> seen(g.size());
    if(root==removed) return seen;
    std::queue<int> q;
    seen[root]=true;
    q.push(root);
    while(!q.empty()) {
        int v=q.front();
        q.pop();
        for(int x:g[v]) if(x!=removed && !seen[x]) { seen[x]=true; q.push(x); }
    }
    return seen;
}
static void check(const Graph& g,int root) {
    const int n=int(g.size());
    auto got=eez::daily::dominator_tree(g,root);
    auto original=reachable(g,root,-1);
    std::vector<std::vector<bool>> without;
    for(int u=0;u<n;++u) without.push_back(reachable(g,root,u));
    for(int v=0;v<n;++v) {
        if(!original[v]) { assert(got[v]==-1); continue; }
        if(v==root) { assert(got[v]==root); continue; }
        int chosen=-1;
        for(int u=0;u<n;++u) if(u!=v && !without[u][v]) {
            // Every other strict dominator must itself dominate u.
            bool deepest=true;
            for(int z=0;z<n;++z) if(z!=v && z!=u && !without[z][v])
                deepest &= !without[z][u];
            if(deepest) { assert(chosen==-1); chosen=u; }
        }
        assert(chosen>=0 && got[v]==chosen);
    }
}
int main() {
    for(int bits=0;bits<(1<<9);++bits) {
        Graph g(3);
        for(int a=0;a<3;++a) for(int b=0;b<3;++b)
            if((bits>>(3*a+b))&1) g[a].push_back(b);
        for(int root=0;root<3;++root) check(g,root);
    }
    std::mt19937 rng(89216);
    for(int t=0;t<4500;++t) {
        int n=1+rng()%14,m=rng()%(2*n*n+1);
        Graph g(n);
        for(int i=0;i<m;++i) g[rng()%n].push_back(rng()%n);
        check(g,rng()%n);
    }
    const int n=200000;
    Graph deep(n);
    for(int v=0;v+1<n;++v) deep[v].push_back(v+1);
    for(int v=1;v<n;++v) deep[v].push_back(0);
    auto d=eez::daily::dominator_tree(deep,0);
    assert(d[0]==0);
    for(int v=1;v<n;++v) assert(d[v]==v-1);
    deep[0].push_back(n-1);
    assert(eez::daily::dominator_tree(deep,0)[n-1]==0);
}
