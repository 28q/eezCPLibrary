#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceGapRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceGapRepair.hpp.html
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Shortest [l,r) in Q to discard so the rest is a subsequence of P; ties minimize l.
inline std::pair<std::size_t,std::size_t> subsequence_gap_repair(
        std::string_view p,std::string_view q) {
    const auto m=q.size();
    std::vector<std::size_t> suffix(m+1);
    suffix[m]=p.size();
    auto j=m;
    for(auto i=p.size(); j && i;) { --i; if(q[j-1]==p[i]) suffix[--j]=i; }
    std::pair<std::size_t,std::size_t> best{0,j};
    std::size_t i=0;
    for(std::size_t l=1;l<=m;++l) {
        while(i<p.size() && p[i]!=q[l-1]) ++i;
        if(i==p.size()) break;
        ++i;
        if(j<l) j=l;
        while(j<m && suffix[j]<i) ++j;
        if(j-l<best.second-best.first) best={l,j};
    }
    return best;
}
} // namespace eez::daily
