#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchDumpSiding.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchDumpSiding.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Load a consecutive nonempty block then empty the entire LIFO siding, with no interleaving.
inline std::optional<std::vector<int>> batch_dump_siding(std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    const auto n=static_cast<std::size_t>(transport_detail::size(p.size()));const auto inf=n+1;
    std::vector<std::size_t> best(n+1,inf),link(n+1),match(n+1);best[0]=0;
    for(std::size_t j=1;j<=n;++j){
        for(std::size_t i=0;i<n;++i)
            match[i]=(p[i]==q[j-1])?1+match[i+1]:0;
        for(std::size_t i=0;i<j;++i)if(match[i]>=j-i && best[i]<best[j]-1){
            best[j]=best[i]+1;link[j]=i;
        }
    }
    if(best[n]==inf)return std::nullopt;
    std::vector<int> ends;for(auto j=n;j>0;j=link[j])ends.push_back(static_cast<int>(j));
    std::reverse(ends.begin(),ends.end());return ends;
}
}
