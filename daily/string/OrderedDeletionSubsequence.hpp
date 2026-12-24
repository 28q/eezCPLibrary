#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedDeletionSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/OrderedDeletionSubsequence.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace eez::daily {

struct OrderedDeletionResult {std::size_t cuts; std::vector<std::size_t> kept;};
// Erase positions in the specified order (original, 0-based, distinct); a prefix is optional.
// Return the largest number of erasures preserving Q as a subsequence, plus surviving indices.
inline std::optional<OrderedDeletionResult> ordered_deletion_subsequence(
        std::string_view p,std::string_view q,std::span<const std::size_t> order) {
    std::vector<std::size_t> when(p.size(),order.size());
    for(std::size_t t=0;t<order.size();++t) {
        const auto i=order[t];
        if(i>=p.size() || when[i]!=order.size()) return std::nullopt;
        when[i]=t;
    }
    auto scan=[&](std::size_t t,std::vector<std::size_t>* keep) {
        std::size_t j=0;
        for(std::size_t i=0;i<p.size() && j<q.size();++i)
            if(when[i]>=t && p[i]==q[j]) {
                if(keep) keep->push_back(i);
                ++j;
            }
        return j==q.size();
    };
    if(!scan(0,nullptr)) return std::nullopt;
    std::size_t lo=0,hi=order.size();
    while(lo<hi) {
        auto d=hi-lo,mid=lo+d/2+d%2;
        if(scan(mid,nullptr)) lo=mid; else hi=mid-1;
    }
    OrderedDeletionResult out{lo,{}};
    scan(lo,&out.kept);
    return out;
}
} // namespace eez::daily
