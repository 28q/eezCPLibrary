#include <cassert>
#include <iostream>
#include <random>
#include "../daily/graph/DirectedVertexFailureSCC.hpp"

using F=eez::daily::DirectedVertexFailureSCC;
using E=std::pair<int,int>;
int main(){
    std::mt19937 rng(55492);
    std::uint64_t pairs=0,parents=0;
    for(int t=0;t<6300;++t){
        const int n=t<4096?4:1+rng()%12;
        std::vector<E> edges;
        if(t<4096){
            int b=0;
            for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(u!=v){
                if(t>>b&1)edges.emplace_back(u,v);
                ++b;
            }
        }else for(unsigned j=0,m=rng()%(2*n*n+1);j<m;++j)
            edges.emplace_back(rng()%n,rng()%n);
        const F index(n,edges);
        for(int f=0;f<n;++f){
            std::vector<std::vector<bool>> r(n,std::vector<bool>(n));
            for(auto [u,v]:edges)if(u!=f && v!=f)r[u][v]=true;
            for(int v=0;v<n;++v)if(v!=f)r[v][v]=true;
            for(int k=0;k<n;++k)for(int u=0;u<n;++u)for(int v=0;v<n;++v)
                r[u][v]=r[u][v]||(r[u][k]&&r[k][v]);
            for(int u=0;u<n;++u)for(int v=0;v<n;++v,++pairs)
                assert(index.same_without(u,v,f)==(r[u][v]&&r[v][u]));
        }
        for(bool rev:{false,true}){
            std::vector<std::vector<int>> g(n);
            for(auto [u,v]:edges){if(rev)std::swap(u,v);g[u].push_back(v);}
            std::vector<int> p(n,-1);
            const auto dfs=[&](auto&& self,int u,int par)->void{
                p[u]=par;
                for(int v:g[u])if(p[v]<0 && index.component_root(v)==index.component_root(u))
                    self(self,v,u);
            };
            for(int v=0;v<n;++v)if(index.component_root(v)==v)dfs(dfs,v,v);
            const auto in=[&](int a,int v){
                while(v!=a && p[v]!=v)v=p[v];
                return v==a;
            };
            for(int v=0;v<n;++v,++parents){
                for(int a=p[v];;a=p[a]){
                    std::vector<bool> seen(n);
                    std::vector<int> todo{v};seen[v]=true;
                    for(std::size_t j=0;j<todo.size();++j)
                        for(int x:g[todo[j]])if(!seen[x] && in(a,x)){seen[x]=true;todo.push_back(x);}
                    if(seen[a]){assert(index.loop_parent(v,rev)==a);break;}
                    assert(p[a]!=a);
                }
            }
        }
    }
    std::cout<<pairs<<" post-deletion pairs, "<<parents<<" loop parents\n";
    constexpr int n=200000;
    std::vector<E> es;
    for(int v=1;v<n;++v)es.emplace_back(v-1,v);
    es.emplace_back(n-1,0);
    const F cycle(n,es);
    assert(!cycle.same_without(1,n-1,0));
    es.clear();
    for(int v=1;v<n;++v){es.emplace_back((v-1)/2,v);es.emplace_back(v,(v-1)/2);}
    const F tree(n,es);
    assert(tree.same_without(3,4,0) && !tree.same_without(1,2,0));
    try{(void)tree.label_without(n,0);assert(false);}catch(const std::out_of_range&){}
    try{const E bad[]={{0,1}};(void)F(1,bad);assert(false);}catch(const std::out_of_range&){}
}
