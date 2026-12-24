#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ChunkQueueRefill.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ChunkQueueRefill.hpp.html
#include <cstddef>
#include <optional>
#include <string_view>
#include "PrefixFunction.hpp"

namespace eez::daily {

// Remove k front bytes and append any k bytes, preserving the length.
// If positive is true, require at least one round, including when P==Q.
inline std::optional<std::size_t> chunk_queue_refill(std::string_view p, std::string_view q,
                                                     std::size_t k, bool positive=false) {
    const auto n=p.size();
    if (q.size()!=n || !k || k>n) return std::nullopt;
    if (!positive && p==q) return 0;
    const auto pi=prefix_function(q);
    std::size_t l=0;
    for(auto c:p) {
        while (l && q[l]!=c) l=pi[l-1];
        if(q[l]==c) ++l;
        // A full match is possible only at the end since P and Q have equal length.
    }
    if(l==n) l=pi[l-1];
    for(;l;l=pi[l-1]) if((n-l)%k==0) return (n-l)/k;
    return n/k + (n%k!=0);
}
} // namespace eez::daily
