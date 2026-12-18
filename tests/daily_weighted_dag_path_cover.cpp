#include "../daily/graph/WeightedDAGPathCover.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 gen(773239);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<3300;++it) {
        const int n=r(9);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),gen);
        std::vector<CostedDAGArc> e;
        if(n>=2) for(int m=r(14);m>0;--m) {
            int a=r(n),b=r(n-1);
            if(b>=a) ++b;
            if(a>b) std::swap(a,b);
            e.push_back({order[a],order[b],r(43)-21});
        }
        std::vector<DAGPathEndpointCost> end(n);
        for(auto& x:end) x={r(31)-15,r(31)-15};
        std::vector<std::optional<I>> best(n+1);
        for(unsigned s=0;s<(1U<<e.size());++s) {
            unsigned starts=0,finishes=0;
            I val=0;
            bool valid=true;
            for(std::size_t j=0;j<e.size();++j) if(s>>j&1U) {
                auto [u,v,c]=e[j];
                if((starts>>v&1U)||(finishes>>u&1U)) {valid=false;break;}
                starts|=1U<<v;finishes|=1U<<u;val+=c;
            }
            if(!valid) continue;
            for(int v=0;v<n;++v) {
                if(!(starts>>v&1U)) val+=end[v].start;
                if(!(finishes>>v&1U)) val+=end[v].finish;
            }
            auto& at=best[n-std::popcount(s)];
            if(!at || val<*at) at=val;
        }
        const WeightedDAGPathCover idx(n,e,end);
        assert(idx.cost_by_path_count()==best);
        auto replay=[&](const CostedDAGPathCover& cover,int k) {
            assert(cover.paths.size()==static_cast<std::size_t>(k));
            unsigned seen=0;
            I cost=0;
            for(const auto& path:cover.paths) {
                assert(path.edges.size()+1==path.vertices.size());
                for(int v:path.vertices) {assert(!(seen>>v&1U));seen|=1U<<v;}
                cost+=end[path.vertices.front()].start+end[path.vertices.back()].finish;
                for(std::size_t i=0;i<path.edges.size();++i) {
                    auto [u,v,w]=e.at(path.edges[i]);
                    assert(u==path.vertices[i] && v==path.vertices[i+1]);cost+=w;
                }
            }
            assert(seen==(1U<<n)-1 && cover.cost==cost && cost==best[k]);
        };
        int minimum=-1;
        for(int k=0;k<=n;++k) {
            auto x=idx.solve(k);
            assert(bool(x)==bool(best[k]));
            if(!x) continue;
            if(minimum<0) minimum=k;
            replay(*x,k);
        }
        assert(minimum>=0);
        replay(*idx.solve(),minimum);
    }
    constexpr I large=std::numeric_limits<I>::max()/16;
    const std::vector<CostedDAGArc> edge{ {0,1,-large} };
    const WeightedDAGPathCover x(2,edge);
    assert(x.solve(1)->cost==-large && x.solve(2)->cost==0);
    const std::vector<CostedDAGArc> cycle{ {0,1,0}, {1,0,0} };
    try { (void)WeightedDAGPathCover(2,cycle);assert(false); }
    catch(const std::invalid_argument&) {}
}
