#include "../daily/tree/DegreeBoundedTreeSubgraph.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 gen(957139);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<4300;++it) {
        const int n=r(14);
        std::vector<TreeDegreeEdge> edges;
        for(int i=1;i<n;++i) if(r(5)) {
            int p=r(i);
            if(r(2)) edges.push_back({p,i,r(29)-14});else edges.push_back({i,p,r(29)-14});
        }
        std::vector<TreeDegreeBounds> rules(n);
        for(auto& rule:rules) {
            rule.lower=it%3==0?0:r(3);
            rule.upper=rule.lower+r(4);
        }
        auto cost=[&](unsigned selected,std::vector<int>* witness)->std::optional<I> {
            std::vector<int> degree(n);
            I w=0;
            for(std::size_t i=0;i<edges.size();++i) if(selected>>i&1U) {
                auto [u,v,price]=edges[i];++degree[u];++degree[v];w+=price;
            }
            for(int i=0;i<n;++i) if(degree[i]<rules[i].lower || rules[i].upper<degree[i]) return std::nullopt;
            if(witness) *witness=degree;
            return w;
        };
        std::optional<I> low,high;
        for(unsigned s=0;s<(1U<<edges.size());++s) if(auto x=cost(s,nullptr)) {
            if(!low || *x<*low) low=x;
            if(!high || *x>*high) high=x;
        }
        for(auto mode:{TreeDegreeObjective::Minimize,TreeDegreeObjective::Maximize}) {
            const auto want=mode==TreeDegreeObjective::Minimize?low:high;
            const auto answer=degree_bounded_tree_subgraph(rules,edges,mode);
            assert(bool(answer)==bool(want));
            if(!answer) continue;
            unsigned set=0;
            for(auto i:answer->edges) {assert(i<edges.size() && !(set>>i&1U));set|=1U<<i;}
            std::vector<int> degrees;
            assert(cost(set,&degrees)==want && answer->weight==want && answer->degree==degrees);
        }
    }
    // AtCoder ABC259 F public samples, with vertices converted to zero-based indices.
    auto sample=[](const auto& upper,const std::vector<TreeDegreeEdge>& e) {
        std::vector<TreeDegreeBounds> rules;
        for(int x:upper) rules.push_back({0,x});
        return degree_bounded_tree_subgraph(rules,e)->weight;
    };
    assert(sample(std::vector<int>{1,2,1,0,2,1,1},
        {{0,1,8},{1,2,9},{1,3,10},{1,4,-3},{4,5,8},{4,6,3}})==28);
    assert(sample(std::vector<int>{0,2,0,1,2,1,0,0,3,0,1,1,1,1,0,0,3,0,1,2},
        {{3,8,583},{3,5,-431},{4,8,325},{16,5,131},{16,1,-520},{1,15,696},{4,6,662},
         {16,14,845},{6,7,307},{12,6,849},{8,18,242},{19,5,909},{6,10,-775},{16,17,557},
         {13,19,95},{17,9,646},{3,2,-168},{0,2,-917},{10,11,30}})==2184);
    constexpr auto high=std::numeric_limits<I>::max();
    const std::vector<TreeDegreeBounds> required{ {1,1}, {1,1} };
    const std::vector<TreeDegreeEdge> big{ {0,1,-high} };
    assert(degree_bounded_tree_subgraph(required,big)->weight==-high);
    constexpr int n=150000;
    std::vector<TreeDegreeEdge> line;
    for(int i=0;i+1<n;++i) line.push_back({i,i+1,1});
    const std::vector<TreeDegreeBounds> degree(n,{0,1});
    assert(degree_bounded_tree_subgraph(degree,line)->weight==n/2);
}
