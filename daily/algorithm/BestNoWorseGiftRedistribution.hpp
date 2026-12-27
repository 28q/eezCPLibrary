#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNoWorseGiftRedistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestNoWorseGiftRedistribution.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/StronglyConnectedComponents.hpp"

namespace eez::daily {
inline std::vector<int> best_no_worse_gift_redistribution(const std::vector<std::vector<int>>& preference){
    using namespace transport_detail;int n=size(preference.size());std::vector<std::vector<int>> ok(n);std::vector<int> seen(n,-1);
    for(int i=0;i<n;++i){check(preference[i].size()==preference.size());bool permit=true;for(int x:preference[i]){check(x>=0 && x<n && seen[x]!=i);seen[x]=i;
            if(permit)ok[i].push_back(x);
            if(x==i)permit=false;}}
    auto comp=scc_ids(ok).id;std::vector<int> best(n);
    for(int i=0;i<n;++i)for(int j:ok[i])if(comp[i]==comp[j]){best[i]=j;break;}
    return best;
}
} // namespace eez::daily
