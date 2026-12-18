#include "../daily/graph/DAGMaximumWeightAntichain.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 gen(138697);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<4400;++it) {
        const int n=r(14);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),gen);
        std::vector<I> weights(n);
        for(I& w:weights) w=r(35)-14;
        std::vector<std::pair<int,int>> edges;
        std::vector<unsigned> reach(n);
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(!r(4)) {
            edges.emplace_back(order[i],order[j]);
            if(!r(3)) edges.push_back(edges.back());
            reach[order[i]]|=1U<<order[j];
        }
        for(int k=0;k<n;++k) for(int u=0;u<n;++u) if(reach[u]>>k&1U) reach[u]|=reach[k];
        auto cost=[&](unsigned mask)->std::optional<I> {
            I value=0;
            for(int u=0;u<n;++u) if(mask>>u&1U) {
                if(reach[u]&mask) return std::nullopt;
                value+=weights[u];
            }
            return value;
        };
        I best=0;
        for(unsigned s=0;s<(1U<<n);++s) if(auto w=cost(s)) best=std::max(best,*w);
        const auto x=maximum_weight_dag_antichain(weights,edges);
        unsigned chosen=0;
        for(int u:x.vertices) {
            assert(u>=0 && u<n && !(chosen>>u&1U));chosen|=1U<<u;
        }
        assert(cost(chosen)==best && x.weight==best);
    }
    // Public ABC354 G samples; equal strings are consolidated to their best weight.
    auto strings=[](const std::vector<std::string>& a,const std::vector<I>& w) {
        std::map<std::string,I> best;
        for(std::size_t i=0;i<a.size();++i) best[a[i]]=std::max(best[a[i]],w[i]);
        std::vector<std::string> s;
        std::vector<I> weights;
        for(const auto& [x,v]:best) {s.push_back(x);weights.push_back(v);}
        std::vector<std::pair<int,int>> edges;
        for(int i=0;i<static_cast<int>(s.size());++i) for(int j=0;j<static_cast<int>(s.size());++j)
            if(i!=j && s[j].find(s[i])!=std::string::npos) edges.emplace_back(i,j);
        return maximum_weight_dag_antichain(weights,edges).weight;
    };
    assert(strings({"atcoder","at","coder","code"},{5,2,3,4})==6);
    assert(strings({"abcd","abc","ab","a","b","c","d","ab","bc","cd"},{100,10,50,30,60,90,80,70,40,20})==260);
    const std::vector<std::pair<int,int>> path{ {0,1}, {1,2} };
    const std::vector<I> signed_path{7,-10,9};
    assert(maximum_weight_dag_antichain(signed_path,path).vertices==std::vector<int>{2});
    constexpr auto high=std::numeric_limits<I>::max();
    const std::vector<I> big{high,-high};
    assert(maximum_weight_dag_antichain(big,{}).weight==high);
    const std::vector<I> cycle_weight{1,2};
    const std::vector<std::pair<int,int>> cycle{ {0,1}, {1,0} };
    try { (void)maximum_weight_dag_antichain(cycle_weight,cycle);assert(false); }
    catch(const std::invalid_argument&) {}
    constexpr int n=100000;
    std::vector<I> all(n,1);
    std::vector<std::pair<int,int>> line;
    for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);
    assert(maximum_weight_dag_antichain(all,line).weight==1);
}
