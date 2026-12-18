#include "../daily/graph/VertexDeletionImpact.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;

int main() {
    std::mt19937 gen(752601);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<5300;++it) {
        const int n=1+r(16),m=r(50);
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> g(n);
        for(int j=0;j<m;++j) {
            const int a=r(n),b=r(n);
            edges.emplace_back(a,b);g[a].push_back(b);g[b].push_back(a);
        }
        std::vector<U> mass(n);
        for(auto& x:mass) x=r(12);
        auto labels=[&](int deleted) {
            std::vector<int> label(n,-1),queue;
            for(int s=0;s<n;++s) if(s!=deleted && label[s]<0) {
                label[s]=s;queue.assign(1,s);
                for(std::size_t i=0;i<queue.size();++i) for(int v:g[queue[i]]) if(v!=deleted && label[v]<0) {
                    label[v]=s;queue.push_back(v);
                }
            }
            return label;
        };
        const auto initial=labels(-1);
        const auto got=vertex_deletion_impact(n,edges,mass);
        for(int v=0;v<n;++v) {
            const auto after=labels(v);
            std::vector<std::pair<int,U>> counts(n);
            for(int u=0;u<n;++u) if(u!=v) {++counts[after[u]].first;counts[after[u]].second+=mass[u];}
            int maximum=0,components=0;
            U max_mass=0,split=0;
            std::vector<std::pair<int,U>> pieces,returned;
            for(int s=0;s<n;++s) if(counts[s].first) {
                ++components;maximum=std::max(maximum,counts[s].first);
                max_mass=std::max(max_mass,counts[s].second);
                if(initial[s]==initial[v]) pieces.push_back(counts[s]);
            }
            for(int a=0;a<n;++a) if(a!=v) for(int b=0;b<a;++b)
                if(b!=v && initial[a]==initial[b] && after[a]!=after[b]) ++split;
            const auto& x=got[v];
            for(auto p:x.pieces) returned.emplace_back(p.size,p.mass);
            std::sort(returned.begin(),returned.end());std::sort(pieces.begin(),pieces.end());
            assert(x.remaining_components==components && x.largest_remaining==maximum && x.largest_remaining_mass==max_mass);
            assert(x.newly_separated_pairs==split && returned==pieces);
        }
    }
    constexpr int n=148000;
    std::vector<std::pair<int,int>> line;
    for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);
    const auto chain=vertex_deletion_impact(n,line);
    for(int v=0;v<n;++v)
        assert(chain[v].newly_separated_pairs==U(v)*(n-v-1) && chain[v].largest_remaining==std::max(v,n-v-1));
    const std::vector<U> heavy{std::numeric_limits<U>::max(),0};
    assert(vertex_deletion_impact(2,{},heavy)[1].largest_remaining_mass==heavy[0]);
}
