#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumFeedbackArcSet.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumFeedbackArcSet.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct FeedbackArcEdge { int from,to; std::uint64_t cost; };
struct FeedbackArcSet {
    std::uint64_t cost;
    std::vector<int> order;
    std::vector<std::size_t> removed;
};

inline FeedbackArcSet minimum_feedback_arc_set(int n,std::span<const FeedbackArcEdge> edges) {
    using Mask=std::uint32_t;
    using Cost=std::uint64_t;
    if (n<0 || n>22) throw std::invalid_argument("feedback arc set requires 0 <= n <= 22");
    std::vector<Cost> matrix(static_cast<std::size_t>(n)*static_cast<std::size_t>(n));
    Cost total=0,loops=0;
    for (auto [a,b,w]:edges) {
        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range("feedback arc endpoint");
        if (w>std::numeric_limits<Cost>::max()-total) throw std::overflow_error("feedback cost sum");
        total+=w;
        if (a==b) loops+=w;
        else matrix[static_cast<std::size_t>(a)*n+b]+=w;
    }
    const Mask bound=Mask{1}<<n;
    std::vector<Cost> dp(bound),to_mask(n);
    std::vector<unsigned char> last(bound);
    for (Mask mask=1;mask<bound;++mask) {
        for (Mask change=mask^(mask-1);change;change&=change-1) {
            const int b=std::countr_zero(change);
            const bool set=bool(mask&(Mask{1}<<b));
            for (int a=0;a<n;++a) {
                const Cost c=matrix[static_cast<std::size_t>(a)*n+b];
                if (set) to_mask[a]+=c; else to_mask[a]-=c;
            }
        }
        dp[mask]=total;
        for (Mask bits=mask;bits;bits&=bits-1) {
            const int v=std::countr_zero(bits);
            const Cost candidate=dp[mask^(Mask{1}<<v)]+to_mask[v];
            if (candidate<=dp[mask]) { dp[mask]=candidate; last[mask]=static_cast<unsigned char>(v); }
        }
    }
    FeedbackArcSet out{dp.back()+loops,{},{}};
    for (Mask mask=bound-1;mask;mask^=Mask{1}<<last[mask]) out.order.push_back(last[mask]);
    std::reverse(out.order.begin(),out.order.end());
    std::vector<int> pos(n);
    for (int i=0;i<n;++i) pos[out.order[i]]=i;
    for (std::size_t i=0;i<edges.size();++i) if (pos[edges[i].from]>=pos[edges[i].to]) out.removed.push_back(i);
    return out;
}
}  // namespace eez::daily
