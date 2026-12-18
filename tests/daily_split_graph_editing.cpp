#include "../daily/graph/SplitGraphEditing.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
static void check(int n,const std::vector<std::pair<int,int>>& input) {
    std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));
    for (auto [u,v]: input) if (u!=v) adj[u][v]=adj[v][u]=true;
    auto cost=[&](int mask) {
        int add=0, remove=0;
        for (int u=0;u<n;++u) for (int v=0;v<u;++v) {
            const bool x=mask>>u&1, y=mask>>v&1;
            if (x && y && !adj[u][v]) ++add;
            if (!x && !y && adj[u][v]) ++remove;
        }
        return std::pair{add,remove};
    };
    int optimum=999;
    for (int mask=0;mask<(1<<n);++mask) {
        const auto [a,b]=cost(mask);
        if (a+b<optimum) optimum=a+b;
    }
    const auto got=minimum_split_graph_editing(n,input);
    assert(got.edit_count()==optimum && got.is_split()==(optimum==0));
    int mask=0, cover=0;
    for (int v:got.clique) { assert(!(cover>>v&1)); mask|=1<<v; cover|=1<<v; }
    for (int v:got.independent) { assert(!(cover>>v&1)); cover|=1<<v; }
    assert(cover==(1<<n)-1);
    const auto [a,b]=cost(mask);
    assert(a==got.add && b==got.remove);
    if (got.is_split()) {
        for (int candidate=0;candidate<(1<<n);++candidate) {
            int size=0; bool clique=true;
            for (int u=0;u<n;++u) if (candidate>>u&1) {
                ++size;
                for (int v=0;v<u;++v) if ((candidate>>v&1) && !adj[u][v]) clique=false;
            }
            if (clique) assert(size<=static_cast<int>(got.clique.size()));
        }
    }
}
int main() {
    for (int n=0;n<=6;++n) for (int bits=0;bits<(1<<(n*(n-1)/2));++bits) {
        std::vector<std::pair<int,int>> edges;
        int e=0;
        for (int u=0;u<n;++u) for (int v=0;v<u;++v,++e)
            if (bits>>e&1) edges.emplace_back(u,v);
        check(n,edges);
    }
    std::mt19937 rng(968716);
    for (int trial=0;trial<3500;++trial) {
        int n=1+rng()%10;
        std::vector<std::pair<int,int>> edges;
        for (int j=rng()%90;j;--j) edges.emplace_back(rng()%n,rng()%n);
        check(n,edges);
    }
    constexpr int n=210000;
    std::vector<std::pair<int,int>> star;
    for (int i=1;i<n;++i) { star.emplace_back(i,0); star.emplace_back(0,i); }
    const auto got=minimum_split_graph_editing(n,star);
    assert(got.is_split() && got.clique.size()==2);
}
