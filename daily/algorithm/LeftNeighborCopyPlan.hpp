#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftNeighborCopyPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// One operation writes a[i] = a[i-1] for 1 <= i < N. A sweep copies
// left-to-right to destinations source+1,...,last, at unit cost per write.
struct LeftNeighborCopyPlan {
    struct Sweep { std::size_t source, last; };
    std::uint64_t count=0;
    std::vector<Sweep> sweeps; // execution order, sources strictly decreasing
    template<class Visit>
    void for_each_copy(Visit visit) const {
        for(auto [source,last]:sweeps)
            for(auto i=source;i<last;) visit(++i);
    }
};

namespace left_neighbor_copy_detail {
template<class Seq,class Eq,class Emit>
bool scan(const Seq& p,const Seq& q,Eq& eq,Emit emit) {
    using S=std::size_t;
    const S n=p.size();if(n!=q.size())return false;
    S upper=n,active=n,right=0; // upper is an exclusive bound on candidate origins
    for(S w=n;w;--w) {
        upper=std::min(upper,w);
        while(upper && !eq(p[upper-1],q[w-1])) --upper;
        if(!upper)return false;
        const S src=upper-1;
        if(src!=active) {
            if(active<right)emit(active,right);
            active=src;right=w-1;
        }
    }
    if(active<right)emit(active,right);
    return true;
}
template<bool Keep,class Seq,class Eq>
std::optional<LeftNeighborCopyPlan> solve(const Seq& p,const Seq& q,Eq& eq) {
    LeftNeighborCopyPlan plan;
    bool overflow=false;
    const bool feasible=scan(p,q,eq,[&](std::size_t s,std::size_t r) {
        const auto d=r-s;
        if(d>std::numeric_limits<std::uint64_t>::max()-plan.count) overflow=true;
        else plan.count+=static_cast<std::uint64_t>(d);
        if constexpr(Keep) plan.sweeps.push_back({s,r});
    });
    if(!feasible)return std::nullopt;
    if(overflow)throw std::overflow_error("left-neighbor copy count exceeds uint64");
    return plan;
}
} // namespace left_neighbor_copy_detail

template<class Seq,class Eq=std::equal_to<>>
bool left_neighbor_copy_reachable(const Seq& p,const Seq& q,Eq eq={}) {
    return left_neighbor_copy_detail::scan(p,q,eq,[](auto,auto){});
}
template<class Seq,class Eq=std::equal_to<>>
std::optional<std::uint64_t> left_neighbor_copy_count(const Seq& p,const Seq& q,Eq eq={}) {
    const auto h=left_neighbor_copy_detail::solve<false>(p,q,eq);
    if(!h)return std::nullopt;
    return h->count;
}
template<class Seq,class Eq=std::equal_to<>>
std::optional<LeftNeighborCopyPlan> left_neighbor_copy_plan(const Seq& p,const Seq& q,Eq eq={}) {
    return left_neighbor_copy_detail::solve<true>(p,q,eq);
}
} // namespace eez::daily
