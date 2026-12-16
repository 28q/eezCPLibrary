#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include "../daily/tree/VirtualForest.hpp"
using namespace eez::daily;

int main(){
    std::mt19937 rng(4775);
    std::uint64_t maps=0,compact_edges=0,paths=0;
    for(int t=0;t<4300;++t){
        const int n=rng()%35;
        std::vector<int> par(n),dep(n),c(n),tin(n),tout(n),roots,anchors,term;
        std::vector<std::vector<int>> g(n),children(n);
        for(int u=0;u<n;++u){
            if(!u || rng()%5==0){par[u]=u;c[u]=u;roots.push_back(u);}
            else{
                const int v=rng()%u;
                par[u]=v;dep[u]=dep[v]+1;c[u]=c[v];
                g[u].push_back(v);g[v].push_back(u);children[v].push_back(u);
            }
        }
        int timer=0;
        const auto dfs=[&](auto&& self,int u)->void{
            tin[u]=timer++;
            for(int v:children[u])self(self,v);
            tout[u]=timer;
        };
        for(int v:roots)dfs(dfs,v);
        std::vector<int> pin(n,-1);
        for(int u=0;u<n;++u)if(pin[c[u]]<0 && rng()%9==0){anchors.push_back(u);pin[c[u]]=u;}
        if(n)for(unsigned j=0,k=rng()%45;j<k;++j)term.push_back(rng()%n);
        const auto lca=[&](int u,int v){
            assert(c[u]==c[v]);
            while(u!=v)if(dep[u]>=dep[v])u=par[u];else v=par[v];
            return u;
        };
        const auto path=[](const auto& graph,int u,int v){
            if(u==v)return std::vector<int>{u};
            std::vector<int> previous(graph.size(),-1),todo{u};
            previous[u]=u;
            for(std::size_t j=0;j<todo.size();++j)
                for(int w:graph[todo[j]])if(previous[w]<0){previous[w]=todo[j];todo.push_back(w);}
            assert(previous[v]>=0);
            std::vector<int> p{v};
            while(p.back()!=u)p.push_back(previous[p.back()]);
            std::reverse(p.begin(),p.end());return p;
        };
        const auto vl=make_virtual_forest(n,term,anchors,[&](int v){return c[v];},
            [&](int v){return tin[v];},[&](int v){return tout[v];},lca);
        assert(vl.terminal_index.size()==term.size());
        for(std::size_t j=0;j<term.size();++j,++maps)assert(vl.vertices[vl.terminal_index[j]]==term[j]);
        const auto k=vl.vertices.size();
        std::vector<std::vector<int>> small(k);
        std::vector<unsigned> used(n),want(n);
        std::vector<int> first(n,-1);
        std::vector<bool> seen(k);
        for(int u:vl.order){
            assert(!seen[u]);seen[u]=true;
            const int v=vl.parent[u],orig=vl.vertices[u];
            if(v<0 && pin[c[orig]]>=0)assert(orig==pin[c[orig]]);
            if(v>=0)assert(seen[v]);
        }
        vl.for_each_edge([&](int a,int b,int u,int v){
            ++compact_edges;
            small[a].push_back(b);small[b].push_back(a);
            const auto p=path(g,u,v);
            for(std::size_t i=1;i<p.size();++i)
                assert(++used[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]==1);
            if(pin[c[u]]>=0)
                assert(path(g,pin[c[u]],u).size()<path(g,pin[c[u]],v).size());
        });
        for(int v:anchors)term.push_back(v);
        for(int v:term){
            int& a=first[c[v]];
            if(a<0)a=v;
            const auto p=path(g,a,v);
            for(std::size_t i=1;i<p.size();++i)want[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]=1;
        }
        assert(used==want);
        if(k)for(int j=0;j<40;++j){
            const unsigned a=rng()%k,b=rng()%k;
            const int u=vl.vertices[a],v=vl.vertices[b];
            if(c[u]!=c[v])continue;
            const auto p=path(small,a,b);
            std::vector<int> combined{u};
            for(std::size_t i=1;i<p.size();++i){
                const auto segment=path(g,vl.vertices[p[i-1]],vl.vertices[p[i]]);
                combined.insert(combined.end(),segment.begin()+1,segment.end());
            }
            assert(combined==path(g,u,v));++paths;
        }
    }
    std::cout<<maps<<" maps, "<<compact_edges<<" edges, "<<paths<<" directed paths\n";
    const std::pair<int,int> edges[]={{0,1},{1,2}};
    const HeavyLightDecomposition tree(3,edges);
    const int v[]={0,2}, duplicate[]={1,1};
    assert(make_virtual_forest(tree,{},duplicate).vertices==std::vector<int>{1});
    try{(void)make_virtual_forest(tree,{},v);assert(false);}catch(const std::invalid_argument&){}
    const int bad[]={3};
    try{(void)make_virtual_forest(tree,bad);assert(false);}catch(const std::out_of_range&){}
}
