#define PROBLEM "https://judge.yosupo.jp/problem/general_weighted_matching"
#include "../../fast/graph/WeightedBlossom.hpp"
#include <iostream>
using namespace eez::fast::weighted_blossom;
int main(){std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<Edge> e(m);for(auto& x:e)std::cin>>x.u>>x.v>>x.weight;
 auto r=solve(n,e);std::cout<<r.ids.size()<<' '<<static_cast<long long>(r.weight)<<'\n';
 for(int i:r.ids)std::cout<<e[i].u<<' '<<e[i].v<<'\n';
}
