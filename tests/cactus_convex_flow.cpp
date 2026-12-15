#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>
#include "../daily/graph/CactusConvexFlow.hpp"

using namespace eez::daily;
using S = std::int64_t;
using W = CactusFlowWide;

W cost(const CactusFlowEdge& e, S f) {
    const auto max = [](W x) {return x > 0 ? x : 0;};
    W ans = W(e.left_slope)*f;
    for (auto [at,jump] : e.hinges) ans += jump*(max(W(f)-at)-max(-W(at)));
    return ans;
}

void verify_failure(const CactusFlowFailure& f, const std::vector<S>& supply,
                    const std::vector<CactusFlowEdge>& es) {
    using F = CactusFlowFailure;
    std::vector<bool> seen(supply.size());
    const int start = f.kind == F::component_balance ? f.first : es[f.first].u;
    seen[start] = true;
    bool more = true;
    while (more) {
        more = false;
        for (int i = 0; i < int(es.size()); ++i) {
            if (f.kind != F::component_balance && (i==f.first || i==f.second)) continue;
            auto [u,v,lo,hi,s,hs] = es[i];
            if (seen[u] != seen[v]) { seen[u]=seen[v]=true; more=true; }
        }
    }
    W sum = 0;
    for (std::size_t v = 0; v < supply.size(); ++v) if (seen[v]) sum += supply[v];
    if (f.kind == F::component_balance) {
        assert(sum != 0 && f.discrepancy == sum && f.second == -1);
    } else if (f.kind == F::bridge_bound) {
        assert(!seen[es[f.first].v] && f.discrepancy == sum && f.second == -1);
        assert(sum < es[f.first].lower || sum > es[f.first].upper);
    } else {
        assert(f.kind == F::cycle_bounds && f.first != f.second);
        assert(!seen[es[f.first].v]);
        const auto& a = es[f.first];
        const auto& b = es[f.second];
        assert(seen[b.u] != seen[b.v]);
        const W lo = W(a.lower) + (seen[b.u] ? W(b.lower) : -W(b.upper));
        const W hi = W(a.upper) + (seen[b.u] ? W(b.upper) : -W(b.lower));
        assert(sum < lo || sum > hi);
        assert(f.discrepancy == (sum < lo ? lo-sum : sum-hi));
    }
}

int main() {
    std::mt19937 rng(190733);
    int feasible = 0, infeasible = 0, certs[3]{};
    for (int r = 0; r < 7500; ++r) {
        const int n = 1 + rng()%7;
        std::vector<std::pair<int,int>> ee;
        for (int v=1; v<n;) {
            const int u=rng()%v, type=rng()%5;
            if (!type) { ++v; continue; }
            ee.emplace_back(u,v);
            int last=v++;
            if (type>=3 && v<n) { ee.emplace_back(last,v); last=v++; }
            if (type>=2) ee.emplace_back(last,u);
        }
        std::shuffle(ee.begin(),ee.end(),rng);
        std::vector<std::vector<CactusFlowHinge>> hh(ee.size());
        std::vector<CactusFlowEdge> es;
        std::vector<S> supply(n), balance(n);
        for (std::size_t j=0; j<ee.size(); ++j) {
            auto [u,v]=ee[j];
            if (rng()&1) std::swap(u,v);
            const S low=int(rng()%7)-3, high=low+int(rng()%4);
            for (int i=0, k=rng()%5;i<k;++i) hh[j].push_back({int(rng()%7)-3,int(rng()%5)});
            std::sort(hh[j].begin(),hh[j].end(),[](auto a,auto b){return a.at<b.at;});
            es.push_back({u,v,low,high,int(rng()%13)-7,hh[j]});
            const S f = low + S(rng()%(high-low+1));
            supply[u]+=f;
            supply[v]-=f;
        }
        if (r%3) {
            const int a=rng()%n,b=rng()%n;
            supply[a]+=1+int(rng()%4);
            if (r%3==1) supply[b]-=1+int(rng()%4);
        }
        std::optional<W> oracle;
        const auto dfs = [&](auto&& self, std::size_t i, W acc) -> void {
            if (i==es.size()) {
                if (balance==supply && (!oracle || acc<*oracle)) oracle=acc;
                return;
            }
            const auto& e=es[i];
            for (S f=e.lower; f<=e.upper; ++f) {
                balance[e.u]+=f; balance[e.v]-=f;
                self(self,i+1,acc+cost(e,f));
                balance[e.u]-=f; balance[e.v]+=f;
            }
        };
        dfs(dfs,0,0);
        const auto answer=cactus_convex_flow(supply,es);
        if (oracle) {
            ++feasible;
            const auto& x=std::get<CactusFlowSolution>(answer);
            assert(x.cost==*oracle && x.flow.size()==es.size());
            W total=0;
            for (std::size_t i=0;i<es.size();++i) {
                const auto& e=es[i];
                const auto f=x.flow[i];
                assert(e.lower<=f && f<=e.upper);
                balance[e.u]+=f; balance[e.v]-=f;
                total+=cost(e,f);
            }
            assert(total==x.cost && balance==supply);
        } else {
            ++infeasible;
            const auto f=std::get<CactusFlowFailure>(answer);
            ++certs[f.kind];
            verify_failure(f,supply,es);
        }
    }
    std::cout << feasible << " feasible, " << infeasible << " infeasible (certs "
              << certs[0] << ',' << certs[1] << ',' << certs[2] << ")\n";
    for (int c : certs) assert(c>0);

    constexpr S min=std::numeric_limits<S>::min(), max=std::numeric_limits<S>::max();
    constexpr S lim=S(1)<<30;
    const S zero[]={0,0};
    const CactusFlowHinge hh[]={{min,1},{max,1}};
    const CactusFlowEdge wide[]={{0,1,min,max,0,hh},{1,0,min,max,lim,{}}};
    const auto x=std::get<CactusFlowSolution>(cactus_convex_flow(zero,wide));
    assert(x.flow[0]==min && x.flow[1]==min && x.cost==W(lim+1)*min);
    const CactusFlowEdge bridge[]={{0,1,min,max,0,{}}};
    const S wide_supply[]={min,max};
    assert(std::get<CactusFlowFailure>(cactus_convex_flow(wide_supply,bridge)).discrepancy==-1);
    const S bad_supply[]={0,0,1,0};
    const CactusFlowEdge bad[]={{0,1,0,1,0,{}},{0,1,0,1,0,{}},{1,0,0,1,0,{}}};
    try { (void)cactus_convex_flow(bad_supply,bad); assert(false); }
    catch (const std::invalid_argument&) {}
    const CactusFlowEdge bad_slope[]={{0,1,min,max,lim,hh}};
    try { (void)cactus_convex_flow(zero,bad_slope); assert(false); }
    catch (const std::invalid_argument&) {}
    constexpr int n=200000;
    std::vector<S> big_supply(n);
    std::vector<CactusFlowEdge> chain;
    for (int i=1;i<n;++i) chain.push_back({i-1,i,0,1,1,{}});
    big_supply.front()=1; big_supply.back()=-1;
    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==n-1);
    chain.push_back({0,n-1,0,1,1,{}});
    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==1);
}
