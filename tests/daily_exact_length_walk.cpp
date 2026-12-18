#include "../daily/graph/ExactLengthWalk.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 gen(82934);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2600;++it) {
        const int n=1+r(8),m=r(27),k=r(19),s=r(n);
        std::vector<ExactWalkArc> g;
        for(int j=0;j<m;++j) g.push_back({r(n),r(n),r(41)-20});
        const ExactLengthWalkIndex index(n,g,k);
        std::vector<std::optional<I>> dist(n);
        dist[s]=0;
        for(int steps=0;steps<=k;++steps) {
            for(int v=0;v<n;++v) {
                assert(index.cost(s,v,steps)==dist[v]);
                const auto w=index.walk(s,v,steps);
                assert(bool(w)==bool(dist[v]));
                if(!w) continue;
                assert(w->vertices.front()==s && w->vertices.back()==v);
                assert(w->edges.size()==static_cast<std::size_t>(steps) && w->vertices.size()==w->edges.size()+1);
                I cost=0;
                for(std::size_t i=0;i<w->edges.size();++i) {
                    const auto [from,to,c]=g.at(w->edges[i]);cost+=c;
                    assert(from==w->vertices[i] && to==w->vertices[i+1]);
                }
                assert(w->cost==cost && cost==dist[v]);
            }
            std::vector<std::optional<I>> next(n);
            for(auto [u,v,w]:g) if(dist[u]) {
                const I d=*dist[u]+w;
                if(!next[v] || d<*next[v]) next[v]=d;
            }
            dist.swap(next);
        }
    }
    // CSES Graph Paths II public sample (zero-based conversion).
    const std::vector<ExactWalkArc> sample{ {0,1,5}, {1,2,4}, {2,0,1}, {2,1,2} };
    assert(ExactLengthWalkIndex(3,sample,8).cost(0,2,8)==27);
    constexpr U large=std::numeric_limits<U>::max();
    const std::vector<ExactWalkArc> zero{ {0,0,0}, {0,1,0} };
    const ExactLengthWalkIndex long_walk(2,zero,large);
    assert(long_walk.cost(0,1,large)==0);
    assert(!long_walk.cost(1,0,large));
    try { (void)long_walk.walk(0,1,large);assert(false); }
    catch(const std::length_error&) {}
    constexpr I hi=std::numeric_limits<I>::max();
    const std::vector<ExactWalkArc> extremes{ {0,1,hi}, {1,0,-hi} };
    const ExactLengthWalkIndex one(2,extremes,1);
    assert(one.cost(0,1,1)==hi && one.cost(1,0,1)==-hi);
    try { (void)ExactLengthWalkIndex(2,extremes,2);assert(false); }
    catch(const std::overflow_error&) {}
    try { (void)ExactLengthWalkIndex(3,{},10,35);assert(false); }
    catch(const std::length_error&) {}
}
