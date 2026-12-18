#include "../daily/graph/SmallTerminalTJoin.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 rng(8946230);
    auto r=[&](unsigned limit){return static_cast<int>(rng()%limit);};
    for(int it=0;it<3400;++it) {
        const int n=1+r(9),m=r(14);
        std::vector<TJoinEdge> e;
        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(12)});
        std::vector<int> terminals;
        const unsigned need=r(1U<<n);
        for(int i=0;i<n;++i) if(need>>i&1U) terminals.push_back(i);
        std::shuffle(terminals.begin(),terminals.end(),rng);
        std::int64_t best=1000;
        for(unsigned mask=0;mask<1U<<m;++mask) {
            unsigned odd=0;
            std::int64_t cost=0;
            for(int i=0;i<m;++i) if(mask>>i&1U) {
                auto [u,v,w]=e[i]; odd^=(1U<<u)^(1U<<v);cost+=w;
            }
            if(odd==need) best=std::min(best,cost);
        }
        const auto got=minimum_small_terminal_t_join(n,e,terminals);
        assert(bool(got)==(best<1000));
        if(got) {
            unsigned mask=0,odd=0;
            std::int64_t cost=0;
            for(auto i:got->edges) {
                auto [u,v,w]=e.at(i);
                assert(!(mask>>i&1U));mask|=1U<<i;
                odd^=(1U<<u)^(1U<<v);cost+=w;
            }
            assert(cost==best && got->weight==cost && odd==need);
        }
    }
    constexpr auto max=std::numeric_limits<std::int64_t>::max();
    const std::vector<TJoinEdge> high{ {0,1,max} };
    const std::vector<int> both{0,1};
    assert(minimum_small_terminal_t_join(2,high,both)->weight==max);
    assert(minimum_small_terminal_t_join(0,{},{})->edges.empty());

    // The all-pair distance sum can exceed the budget, but there is a finite optimum.
    const std::vector<TJoinEdge> large{ {0,1,0}, {1,2,max}, {2,3,0} };
    const std::vector<int> all{0,1,2,3};
    assert(minimum_small_terminal_t_join(4,large,all)->weight==0);
    std::vector<TJoinEdge> chain;
    std::vector<int> terminal(22);
    std::iota(terminal.begin(),terminal.end(),0);
    for(int i=0;i<21;++i) chain.push_back({i,i+1,1});
    const auto result=minimum_small_terminal_t_join(22,chain,terminal);
    assert(result->weight==11 && result->edges.size()==11);
}
