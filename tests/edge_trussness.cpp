#include "../fast/graph/EdgeTrussness.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using Edge=std::pair<int,int>;
using Edges=std::vector<Edge>;
using eez::fast::edge_trussness;

// For every k, repeatedly recount supports from a separate adjacency matrix
// and discard, simultaneously, all edges that fail the current threshold.
static std::vector<int> oracle(int n,const Edges& e) {
    const int m=static_cast<int>(e.size());
    std::vector<int> ret(m,2);
    for (int k=3;k<=n;++k) {
        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));
        for (auto [u,v]:e) adj[u][v]=adj[v][u]=true;
        bool changed;
        do {
            changed=false;
            std::vector<int> del;
            for (int i=0;i<m;++i) {
                auto [u,v]=e[i];
                if (!adj[u][v]) continue;
                int c=0;
                for (int w=0;w<n;++w) c+=adj[u][w]&&adj[v][w];
                if (c<k-2) del.push_back(i);
            }
            for (int i:del) {
                auto [u,v]=e[i]; adj[u][v]=adj[v][u]=false; changed=true;
            }
        } while (changed);
        for (int i=0;i<m;++i) {
            auto [u,v]=e[i];
            if (adj[u][v]) ret[i]=k;
        }
    }
    return ret;
}
static void same(int n,const Edges& edges,int want) {
    auto r=edge_trussness(n,edges);
    assert(r==std::vector<int>(edges.size(),want));
}

int main(){
    assert(edge_trussness(0,{}).empty());
    bool neg=false, vertex=false, loop=false, parallel=false;
    try { edge_trussness(-1,{}); } catch (const std::invalid_argument&) { neg=true; }
    try { edge_trussness(5,Edges{ {5,0} }); } catch (const std::out_of_range&) { vertex=true; }
    try { edge_trussness(4,Edges{ {0,1},{3,3} }); } catch (const std::invalid_argument&) { loop=true; }
    try { edge_trussness(4,Edges{ {1,2},{2,0},{2,1} }); } catch (const std::invalid_argument&) { parallel=true; }
    assert(neg&&vertex&&loop&&parallel);
    Edges diamond{ {0,1},{1,2},{2,0},{0,3},{1,3},{3,4} };
    assert(edge_trussness(5,diamond)==std::vector<int>({3,3,3,3,3,2}));
    std::mt19937 g(712367);
    for(int t=0;t<800;++t){
        int n=1+int(g()%19),p=int(g()%101);
        Edges e;
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<p)
            e.push_back((g()&1)?Edge{i,j}:Edge{j,i});
        std::shuffle(e.begin(),e.end(),g);
        assert(edge_trussness(n,e)==oracle(n,e));
    }
    Edges clique,bipartite,book{ {0,1} },path;
    for(int i=0;i<105;++i) for(int j=i+1;j<105;++j) clique.push_back({i,j});
    same(105,clique,105);
    for(int i=0;i<160;++i) for(int j=0;j<160;++j) bipartite.push_back({i,160+j});
    same(320,bipartite,2);
    for(int i=2;i<30002;++i) {book.push_back({0,i}); book.push_back({1,i});}
    same(30002,book,3);
    for(int i=0;i<100000;++i) path.push_back({i,i+1});
    same(100001,path,2);
    // Chain of K4s sharing edges, with one bridge and an isolated triangle.
    Edges chain;
    const int cliques=4100;
    for(int i=0;i<cliques;++i) {
        int u=2*i;
        for(int a=0;a<4;++a) for(int b=a+1;b<4;++b)
            if(i==0 || !(a==0 && b==1)) chain.push_back({u+a,u+b});
    }
    const int x=2*cliques+2;
    const auto count=chain.size();
    chain.insert(chain.end(),{Edge{x-1,x},Edge{x,x+1},Edge{x+1,x+2},Edge{x+2,x}});
    auto c=edge_trussness(x+3,chain);
    assert(std::all_of(c.begin(),c.begin()+count,[](int z){return z==4;}));
    assert(c[count]==2 && c[count+1]==3 && c[count+2]==3 && c[count+3]==3);
}
