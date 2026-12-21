#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MatrixChainPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MatrixChainPlan.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MatrixChainStep { std::size_t begin,split,end; };
struct MatrixChainPlan {
    std::uint64_t cost;
    std::vector<MatrixChainStep> steps;
};

// Matrix i has shape dimensions[i] x dimensions[i+1].
inline std::optional<MatrixChainPlan> matrix_chain_plan(std::span<const std::uint64_t> dimensions) {
    using U=std::uint64_t;
    using I=std::size_t;
    constexpr auto max=std::numeric_limits<U>::max();
    if(dimensions.empty()) throw std::invalid_argument("matrix chain requires at least one dimension");
    for(auto d:dimensions) if(!d) throw std::invalid_argument("matrix dimension must be positive");
    const auto n=dimensions.size()-1;
    std::vector<std::vector<std::optional<U>>> dp(n+1,std::vector<std::optional<U>>(n+1));
    std::vector<std::vector<I>> pick(n+1,std::vector<I>(n+1));
    for(I i=0;i<=n;++i) {
        dp[i][i]=0;
        if(i<n) dp[i][i+1]=0;
    }
    for(I len=2;len<=n;++len) for(I l=0;l<=n-len;++l) {
        const auto r=l+len;
        if(dimensions[l]>max/dimensions[r]) continue;
        const auto ac=dimensions[l]*dimensions[r];
        for(auto j=l+1;j<r;++j) {
            if(!dp[l][j] || !dp[j][r] || ac>max/dimensions[j]) continue;
            const auto op=ac*dimensions[j],x=*dp[l][j],y=*dp[j][r];
            if(x>max-y || x+y>max-op) continue;
            const auto cand=x+y+op;
            if(!dp[l][r] || cand<*dp[l][r]) { dp[l][r]=cand;pick[l][r]=j; }
        }
    }
    if(!dp[0][n]) return std::nullopt;
    MatrixChainPlan out{*dp[0][n],{}};
    struct Frame { I l,r;bool done; };
    std::vector<Frame> stack{{0,n,false}};
    while(!stack.empty()) {
        const auto [l,r,done]=stack.back();stack.pop_back();
        if(r-l<=1) continue;
        const auto j=pick[l][r];
        if(done) out.steps.push_back({l,j,r});
        else {
            stack.push_back({l,r,true});
            stack.push_back({j,r,false});
            stack.push_back({l,j,false});
        }
    }
    return out;
}
}  // namespace eez::daily
