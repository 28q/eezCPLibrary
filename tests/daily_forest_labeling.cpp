#include "../daily/tree/ForestLabeling.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using namespace eez::daily;

int main() {
    using I=std::int64_t;
    using C=ForestLabelCost;
    std::mt19937 gen(526449);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2800;++it) {
        const int n=r(9);
        std::vector<std::vector<C>> unary(n);
        auto cost=[&]()->C {if(r(6)==0) return std::nullopt;return r(29)-14;};
        for(auto& row:unary) {
            row.resize(1+r(4));
            for(auto& c:row) c=cost();
        }
        std::vector<ForestLabelEdge> edges;
        for(int u=1;u<n;++u) if(r(4)) {
            int a=u,b=r(u);
            if(r(2)) std::swap(a,b);
            ForestLabelEdge edge{a,b,std::vector<std::vector<C>>(unary[a].size(),std::vector<C>(unary[b].size()))};
            for(auto& row:edge.cost) for(auto& c:row) c=cost();
            edges.push_back(std::move(edge));
        }
        auto evaluate=[&](const std::vector<std::size_t>& a)->C {
            I sum=0;
            for(int u=0;u<n;++u) {
                const auto c=unary[u].at(a.at(u));if(!c) return std::nullopt;sum+=*c;
            }
            for(const auto& e:edges) {
                const auto c=e.cost.at(a[e.u]).at(a[e.v]);if(!c) return std::nullopt;sum+=*c;
            }
            return sum;
        };
        C best;
        std::vector<std::vector<C>> forced(n);
        for(int u=0;u<n;++u) forced[u].resize(unary[u].size());
        std::vector<std::size_t> assignment(n);
        auto enumerate=[&](auto self,int i)->void {
            if(i==n) {
                const C value=evaluate(assignment);
                if(!value) return;
                if(!best || *value<*best) best=value;
                for(int u=0;u<n;++u) {
                    auto& at=forced[u][assignment[u]];
                    if(!at || *value<*at) at=value;
                }
                return;
            }
            for(std::size_t j=0;j<unary[i].size();++j) {assignment[i]=j;self(self,i+1);}
        };
        enumerate(enumerate,0);
        const auto answer=minimum_cost_forest_labeling(unary,edges);
        assert(bool(answer)==bool(best));
        if(answer) {
            assert(answer->cost==best && evaluate(answer->labels)==best && answer->forced_cost==forced);
        }
    }
    const std::vector<std::vector<C>> large{{std::numeric_limits<I>::max()}};
    assert(minimum_cost_forest_labeling(large,{})->cost==std::numeric_limits<I>::max());
    constexpr int n=85000;
    std::vector<std::vector<C>> unary(n,{0,1});
    std::vector<ForestLabelEdge> edges;
    for(int i=0;i+1<n;++i) edges.push_back({i,i+1,{{0,std::nullopt},{std::nullopt,0}}});
    const auto line=minimum_cost_forest_labeling(unary,edges);
    assert(line && line->cost==0 && line->forced_cost[0][1]==n && line->forced_cost.back()[1]==n);
}
