#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "../../daily/graph/CactusConvexFlow.hpp"

using namespace eez::daily;
std::string decimal(CactusFlowWide x) {
    const bool negative=x<0;
    if (negative) x=-x; // The objective fits in strictly fewer than 127 bits.
    std::string result;
    do { result.push_back(char('0'+x%10)); x/=10; } while (x);
    if (negative) result.push_back('-');
    std::reverse(result.begin(),result.end());
    return result;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m) || n<0 || m<0) return 1;
    std::vector<std::int64_t> supply(n);
    for (auto& x:supply) if (!(std::cin>>x)) return 1;
    std::vector<CactusFlowEdge> edges(m);
    std::vector<std::vector<CactusFlowHinge>> hinges(m);
    for (int i=0;i<m;++i) {
        auto& e=edges[i];
        int k;
        if (!(std::cin>>e.u>>e.v>>e.lower>>e.upper>>e.left_slope>>k) || k<0) return 1;
        hinges[i].resize(k);
        for (auto& h:hinges[i]) if (!(std::cin>>h.at>>h.jump)) return 1;
        e.hinges=hinges[i];
    }
    const auto result=cactus_convex_flow(supply,edges);
    if (const auto* r=std::get_if<CactusFlowSolution>(&result)) {
        std::cout<<decimal(r->cost)<<'\n';
        for (auto f:r->flow) std::cout<<f<<'\n';
    } else {
        const auto f=std::get<CactusFlowFailure>(result);
        std::cout<<"INFEASIBLE "<<f.kind<<' '<<f.first<<' '<<f.second<<' '
                 <<decimal(f.discrepancy)<<'\n';
    }
}
