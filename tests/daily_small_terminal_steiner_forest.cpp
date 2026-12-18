#include "../daily/graph/SmallTerminalSteinerForest.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;

int main() {
    std::mt19937 gen(566084);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<3100;++it) {
        const int n=1+r(9),m=r(13);
        std::vector<SteinerForestEdge> e;
        for(int i=0;i<m;++i) e.push_back({r(n),r(n),static_cast<U>(r(19))});
        std::vector<std::pair<int,int>> demand;
        for(int j=r(7);j>0;--j) demand.emplace_back(r(n),r(n));
        auto cost=[&](unsigned s,bool forest)->std::optional<U> {
            std::vector<int> label(n);
            std::iota(label.begin(),label.end(),0);
            U value=0;
            for(int i=0;i<m;++i) if(s>>i&1U) {
                const auto [u,v,w]=e[i];
                const int a=label[u],b=label[v];
                if(forest && a==b) return std::nullopt;
                for(int& x:label) if(x==a) x=b;
                value+=w;
            }
            for(auto [a,b]:demand) if(label[a]!=label[b]) return std::nullopt;
            return value;
        };
        std::optional<U> best;
        for(unsigned s=0;s<(1U<<m);++s) if(auto tot=cost(s,false);tot && (!best || *tot<*best)) best=tot;
        const auto result=minimum_small_terminal_steiner_forest(n,e,demand);
        assert(bool(result)==bool(best));
        if(result) {
            unsigned set=0;
            for(auto i:result->edges) {assert(i<e.size() && !(set>>i&1U));set|=1U<<i;}
            assert(cost(set,true)==best && result->weight==*best);
        }
    }
    const std::vector<SteinerForestEdge> separate{ {0,1,1}, {2,3,1}, {1,2,100} };
    const std::vector<std::pair<int,int>> pairs{ {0,1}, {2,3} };
    assert(minimum_small_terminal_steiner_forest(4,separate,pairs)->weight==2);
    const std::vector<SteinerForestEdge> shared{ {0,4,1}, {4,1,1}, {4,5,2}, {5,2,1}, {5,3,1} };
    const std::vector<std::pair<int,int>> cross{ {0,2}, {1,3} };
    assert(minimum_small_terminal_steiner_forest(6,shared,cross)->weight==6);
    const std::vector<std::pair<int,int>> one{ {0,1} };
    const U hi=std::numeric_limits<std::int64_t>::max();
    const std::vector<SteinerForestEdge> high{ {0,1,hi} };
    assert(minimum_small_terminal_steiner_forest(2,high,one)->weight==hi);
    try {(void)minimum_small_terminal_steiner_forest(2,high,one,7);assert(false);}
    catch(const std::length_error&) {}
}
