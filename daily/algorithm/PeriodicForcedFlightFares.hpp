#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicForcedFlightFares.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicForcedFlightFares.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct PeriodicForcedFlightFares {
    struct Arc {int from,to; std::vector<std::uint32_t> fare;};
    static std::optional<std::uint64_t> minimum(int n,const std::vector<Arc>& arcs,int s,int t,int days) {
        using transport_detail::check;
        check(0<=s && s<n && 0<=t && t<n && days>=0);
        for(const auto& e:arcs) check(e.from>=0 && e.from<n && e.to>=0 && e.to<n && e.from!=e.to && !e.fare.empty());
        using U=std::uint64_t;
        const U inf=std::numeric_limits<U>::max();
        std::vector<U> cur(n,inf),next(n); cur[s]=0;
        for(int d=0;d<days;++d) {
            std::fill(next.begin(),next.end(),inf);
            for(const auto& e:arcs) if(auto w=e.fare[d%e.fare.size()];w && cur[e.from]!=inf)
                next[e.to]=std::min(next[e.to],cur[e.from]+w);
            cur.swap(next);
        }
        if(cur[t]==inf) return std::nullopt;
        return cur[t];
    }
};
} // namespace eez::daily
