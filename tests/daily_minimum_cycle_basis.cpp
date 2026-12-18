#include "../daily/graph/MinimumCycleBasis.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;

int main() {
    std::mt19937 gen(358476);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2500;++it) {
        const int n=1+r(9),m=r(13);
        std::vector<CycleBasisEdge> edges;
        for(int i=0;i<m;++i) edges.push_back({r(n),r(n),static_cast<U>(r(16))});
        auto insert=[](unsigned mask,std::vector<unsigned>& pivot) {
            for(std::size_t j=pivot.size();j-->0;) if(mask>>j&1U) {
                if(!pivot[j]) {pivot[j]=mask;return true;}
                mask^=pivot[j];
            }
            return false;
        };
        std::vector<std::pair<U,unsigned>> even;
        for(unsigned s=1;s<(1U<<m);++s) {
            unsigned odd=0;
            U cost=0;
            for(int j=0;j<m;++j) if(s>>j&1U) {
                auto [u,v,w]=edges[j];odd^=(1U<<u)^(1U<<v);cost+=w;
            }
            if(!odd) even.emplace_back(cost,s);
        }
        std::sort(even.begin(),even.end());
        std::vector<unsigned> pivot(m);
        U optimum=0;
        std::size_t rank=0;
        for(auto [cost,s]:even) if(insert(s,pivot)) {optimum+=cost;++rank;}
        const auto result=minimum_cycle_basis(n,edges);
        assert(result.size()==rank);
        std::fill(pivot.begin(),pivot.end(),0);
        U actual=0;
        for(const auto& cycle:result) {
            assert(cycle.edges.size()+1==cycle.vertices.size() && cycle.vertices.front()==cycle.vertices.back());
            unsigned mask=0,touched=0;
            U weight=0;
            for(std::size_t j=0;j<cycle.edges.size();++j) {
                const auto id=cycle.edges[j];
                auto [u,v,w]=edges.at(id);
                const int a=cycle.vertices[j],b=cycle.vertices[j+1];
                assert((u==a && v==b)||(u==b && v==a));
                assert(!(mask>>id&1U) && !(touched>>a&1U));
                mask|=1U<<id;touched|=1U<<a;weight+=w;
            }
            assert(weight==cycle.weight && insert(mask,pivot));
            actual+=weight;
        }
        assert(actual==optimum);
    }
    std::vector<CycleBasisEdge> loops;
    for(U i=0;i<95;++i) loops.push_back({0,0,i});
    const auto all=minimum_cycle_basis(1,loops);
    assert(all.size()==loops.size());
    for(std::size_t i=0;i<loops.size();++i)
        assert(all[i].weight==i && all[i].edges==std::vector<std::size_t>{i});
    const std::vector<CycleBasisEdge> high{{0,0,static_cast<U>(std::numeric_limits<std::int64_t>::max())}};
    assert(minimum_cycle_basis(1,high)[0].weight==high[0].weight);
}
