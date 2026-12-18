#include "../daily/graph/DegreeTwoKernel.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <tuple>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(617320);
    for(int trial=0;trial<7200;++trial) {
        const int core=1+rng()%10;
        int n=core;
        std::vector<E> input;
        for(int e=rng()%24;e;--e) {
            int u=rng()%core,v=rng()%core;
            for(int chain=rng()%5;chain;--chain) {
                input.emplace_back(u,n);
                u=n++;
            }
            input.emplace_back(u,v);
        }
        std::shuffle(input.begin(),input.end(),rng);
        std::vector<int> pins,degree(n);
        std::vector<bool> protected_vertex(n);
        for(int v=0;v<n;++v)if(rng()%11==0){pins.push_back(v);protected_vertex[v]=true;}
        std::vector<std::tuple<int,int,int>> weighted;
        std::vector<int> weights;
        std::vector<std::vector<int>> adj(n);
        for(auto [u,v]:input){
            ++degree[u];++degree[v];adj[u].push_back(v);adj[v].push_back(u);
            const int w=rng()%31;weights.push_back(w);weighted.emplace_back(u,v,w);
        }
        auto result=degree_two_kernel(n,input,pins);
        std::vector<bool> keep(n),seen(n);
        for(int u=0;u<n;++u)keep[u]=degree[u]!=2||protected_vertex[u];
        for(int u=0;u<n;++u)if(!seen[u]){
            std::vector<int> q{u};seen[u]=true;bool has=false;
            for(std::size_t i=0;i<q.size();++i) {
                has|=keep[q[i]];
                for(int v:adj[q[i]])if(!seen[v]){q.push_back(v);seen[v]=true;}
            }
            if(!has)keep[u]=true;
        }
        std::vector<int> appearances(n),used(input.size());
        std::vector<std::tuple<int,int,int>> reduced;
        for(std::size_t k=0;k<result.chains.size();++k) {
            const auto& r=result.chains[k];
            assert(r.vertices.size()==r.edges.size()+1);
            assert(result.kernel_to_original[r.from]==r.vertices.front());
            assert(result.kernel_to_original[r.to]==r.vertices.back());
            int w=0;
            for(std::size_t i=0;i<r.edges.size();++i) {
                auto e=r.edges[i];assert(e<input.size() && !used[e]++);
                const auto [u,v]=input[e];
                const int a=r.vertices[i],b=r.vertices[i+1];
                assert((u==a&&v==b)||(u==b&&v==a));
                const auto loc=result.edge_location[e];
                assert(loc.chain==k&&loc.offset==i);
                w+=weights[e];
                if(i){++appearances[a];assert(result.suppressed_vertex[a]->chain==k&&result.suppressed_vertex[a]->offset==i);}
            }
            reduced.emplace_back(r.from,r.to,w);
        }
        for(int u=0;u<n;++u) {
            const int x=result.original_to_kernel[u];
            assert((x>=0)==keep[u]);
            if(x>=0)assert(result.kernel_to_original[x]==u&&!result.suppressed_vertex[u]&&appearances[u]==0);
            else assert(appearances[u]==1);
        }
        for(int x:used)assert(x==1);
        auto distances=[](int size,const auto& e) {
            std::vector<std::vector<int>> d(size,std::vector<int>(size,999999));
            for(int u=0;u<size;++u)d[u][u]=0;
            for(auto [u,v,w]:e)d[u][v]=d[v][u]=std::min(d[u][v],w);
            for(int k=0;k<size;++k)for(int u=0;u<size;++u)for(int v=0;v<size;++v)
                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);
            return d;
        };
        if(trial%6==0) {
            const auto orig=distances(n,weighted),comp=distances(result.kernel_to_original.size(),reduced);
            for(std::size_t a=0;a<comp.size();++a)for(std::size_t b=0;b<comp.size();++b)
                assert(comp[a][b]==orig[result.kernel_to_original[a]][result.kernel_to_original[b]]);
        }
    }
    constexpr int n=215000;
    std::vector<E> cycle;
    for(int v=0;v<n;++v)cycle.emplace_back(v,(v+1)%n);
    const auto pure=degree_two_kernel(n,cycle);
    assert(pure.chains.size()==1&&pure.chains[0].from==pure.chains[0].to&&pure.chains[0].edges.size()==n);
    const auto pinned=degree_two_kernel(n,cycle,std::vector<int>{10,n-2});
    assert(pinned.kernel_to_original.size()==2&&pinned.chains.size()==2);
}
