#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceHorizontalVerticalStrokes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceHorizontalVerticalStrokes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FenceStrokeBatch {
    enum Kind {horizontal,vertical} kind;
    std::size_t left,right; std::int64_t times;
};
struct FenceStrokeAnswer { std::size_t moves; std::vector<FenceStrokeBatch> batches; };
// Horizontal: add 1 to all deficits on a nonempty interval without overshoot.
// Vertical: finish one position to Q in one move.
inline std::optional<FenceStrokeAnswer> fence_horizontal_vertical_strokes(
        std::span<const int> p,std::span<const int> q) {
    const std::size_t n=p.size();
    if (n!=q.size()) return std::nullopt;
    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error("sequence too long");
    FenceStrokeAnswer ans{0,{}};
    if (!n) return ans;
    std::vector<std::int64_t> h(n);
    std::vector<std::size_t> l(n,n),r(n,n),parent(n,n),lo(n),hi(n),dp(n),stack,order;
    for(std::size_t i=0;i<n;++i) {
        h[i]=std::int64_t(q[i])-p[i];if(h[i]<0) return std::nullopt;
        std::size_t last=n;
        while(!stack.empty() && h[stack.back()]>h[i]) {last=stack.back();stack.pop_back();}
        if(!stack.empty()) {r[stack.back()]=i;parent[i]=stack.back();}
        if(last!=n) {l[i]=last;parent[last]=i;}
        stack.push_back(i);
    }
    const auto root=stack.front(); stack.clear(); stack.push_back(root);
    while(!stack.empty()) {
        const auto v=stack.back();stack.pop_back();order.push_back(v);
        if(l[v]!=n) stack.push_back(l[v]);
        if(r[v]!=n) stack.push_back(r[v]);
    }
    std::vector<bool> vertical(n);
    for(std::size_t j=order.size();j--;) {
        const auto v=order[j];lo[v]=l[v]==n?v:lo[l[v]];hi[v]=r[v]==n?v+1:hi[r[v]];
        const auto base=parent[v]==n?0:h[parent[v]];
        auto cost=h[v]-base+std::int64_t(l[v]==n?0:dp[l[v]])+std::int64_t(r[v]==n?0:dp[r[v]]);
        // On a tie prefer horizontal if the minimum is already at the base.
        vertical[v]=std::int64_t(hi[v]-lo[v])<cost;
        dp[v]=vertical[v]?hi[v]-lo[v]:std::size_t(cost);
    }
    ans.moves=dp[root];stack.push_back(root);
    while(!stack.empty()) {
        const auto v=stack.back();stack.pop_back();
        if(vertical[v]) {
            for(std::size_t i=lo[v];i<hi[v];++i) ans.batches.push_back({FenceStrokeBatch::vertical,i,i+1,1});
        } else {
            const auto d=h[v]-(parent[v]==n?0:h[parent[v]]);
            if(d) ans.batches.push_back({FenceStrokeBatch::horizontal,lo[v],hi[v],d});
            if(r[v]!=n) stack.push_back(r[v]);
            if(l[v]!=n) stack.push_back(l[v]);
        }
    }
    return ans;
}
}  // namespace eez::daily
