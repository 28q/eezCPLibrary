#include "../daily/graph/HypergraphDerivation.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using W=std::uint64_t;
    std::mt19937 rng(610344);
    for(int trial=0;trial<6300;++trial) {
        const int n=1+rng()%9;
        std::vector<DerivationRule> rules;
        for(int m=rng()%31;m;--m) {
            DerivationRule r{static_cast<int>(rng()%n),rng()%9,{}};
            for(int i=rng()%5;i;--i)r.premises.push_back(rng()%n);
            rules.push_back(std::move(r));
        }
        for(auto mode:{DerivationCost::sum,DerivationCost::parallel_max}) {
            std::vector<std::optional<W>> oracle(n);
            // Bellman-style synchronous relaxation bounds the derivation-tree height.
            for(int round=0;round<n+1;++round) {
                auto next=oracle;
                for(const auto& r:rules) {
                    W value=0;bool finite=true;
                    for(int p:r.premises) {
                        if(!oracle[p]){finite=false;break;}
                        if(mode==DerivationCost::sum)value+=*oracle[p];
                        else value=std::max(value,*oracle[p]);
                    }
                    if(finite && (!next[r.head] || *next[r.head]>value+r.cost))
                        next[r.head]=value+r.cost;
                }
                oracle=std::move(next);
            }
            const auto a=minimum_hypergraph_derivation(n,rules,mode);
            assert(a.cost==oracle);
            std::vector<bool> visited(n);
            for(int v:a.order) {
                assert(!visited[v]&&a.chosen_rule[v]&&a.cost[v]);
                const auto& choice=rules[*a.chosen_rule[v]];
                assert(choice.head==v);
                W value=0;
                for(int p:choice.premises) {
                    assert(visited[p]);
                    if(mode==DerivationCost::sum)value+=*a.cost[p];
                    else value=std::max(value,*a.cost[p]);
                }
                assert(value+choice.cost==*a.cost[v]);
                visited[v]=true;
            }
            for(int v=0;v<n;++v)assert(visited[v]==bool(oracle[v]) && visited[v]==bool(a.chosen_rule[v]));
        }
    }
    constexpr int n=175000;
    std::vector<DerivationRule> rules{ {0,1,{}} };
    for(int v=1;v<n;++v)rules.push_back({v,1,{v-1}});
    rules.push_back({0,0,{n-1}});
    assert(minimum_hypergraph_derivation(n,rules).cost.back()==n);
    const auto max=std::numeric_limits<W>::max();
    const std::vector<DerivationRule> wide{ {0,max,{}},{1,0,{0}},{2,1,{0}},{3,0,{0,0}} };
    const auto a=minimum_hypergraph_derivation(4,wide);
    assert(a.cost[1]==max && !a.cost[2] && !a.cost[3]);
    const auto b=minimum_hypergraph_derivation(4,wide,DerivationCost::parallel_max);
    assert(b.cost[3]==max && !b.cost[2]);
}
