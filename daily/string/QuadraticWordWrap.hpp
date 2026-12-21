#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/QuadraticWordWrap.hpp
// https://28q.github.io/eezCPLibrary/daily/string/QuadraticWordWrap.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct QuadraticWordWrap {
    std::uint64_t cost;
    std::vector<std::size_t> boundaries;
};

// Word widths, fixed inter-word gap, and line capacity are measured in the same units.
inline std::optional<QuadraticWordWrap>
quadratic_word_wrap(std::span<const std::uint32_t> words,std::uint32_t width,
                    std::uint32_t gap=1,bool last_line_free=true) {
    using I=std::size_t;
    using U=std::uint64_t;
    constexpr I limit=2000000;
    if (width>limit || gap>limit) throw std::invalid_argument("quadratic wrap width or gap exceeds 2000000");
    const I n=words.size();
    if (n>limit) throw std::length_error("quadratic wrap needs at most 2000000 words");
    if (!n) return QuadraticWordWrap{0,{0}};
    std::vector<U> x(n+1),dp(n+1);
    std::vector<I> parent(n+1);
    for (I i=0;i<n;++i) {
        if (words[i]>width) return std::nullopt;
        x[i+1]=x[i]+words[i]+gap;
    }
    const U capacity=U(width)+gap;
    const I none=n+1;
    std::vector<I> tree(4*(n+1),none);
    const auto value=[&](I i,I j) {
        const U unused=x[i]+capacity-x[j]; // only called over the feasible interval of line i
        return std::pair{dp[i]+unused*unused,i};
    };
    const auto better=[&](I a,I b,I j) { return a!=none && (b==none || value(a,j)<value(b,j)); };

    // Inside a covered segment, all candidates have the same x^2 term.
    const auto add_line=[&](auto&& self,I v,I l,I r,I src)->void {
        if (tree[v]==none) {tree[v]=src;return;}
        const I m=(l+r)/2;
        const bool left=better(src,tree[v],l),mid=better(src,tree[v],m);
        if (mid) std::swap(src,tree[v]);
        if (r-l<=1) return;
        if (left!=mid) self(self,2*v,l,m,src);
        else self(self,2*v+1,m,r,src);
    };
    const auto add_range=[&](auto&& self,I v,I l,I r,I a,I b,I src)->void {
        if (b<=l || r<=a) return;
        if (a<=l && r<=b) {add_line(add_line,v,l,r,src);return;}
        const I m=(l+r)/2;
        self(self,2*v,l,m,a,b,src);
        self(self,2*v+1,m,r,a,b,src);
    };
    const auto insert=[&](I i) {
        const I end=static_cast<I>(std::upper_bound(x.begin(),x.end(),x[i]+capacity)-x.begin());
        add_range(add_range,1,0,n+1,i+1,end,i);
    };
    insert(0);
    for (I j=1;j<=n;++j) {
        I v=1,l=0,r=n+1,best=none;
        while (true) {
            if (better(tree[v],best,j)) best=tree[v];
            if (r-l==1) break;
            const I m=(l+r)/2;
            if (j<m) {v*=2;r=m;}
            else {v=2*v+1;l=m;}
        }
        const auto [z,i]=value(best,j);
        dp[j]=z;
        parent[j]=i;
        if (j<n) insert(j);
    }

    if (last_line_free) {
        auto best=std::pair{dp[n-1],n-1};
        for (I i=0;i<n;++i)
            if (x[i]+capacity>=x[n]) best=std::min(best,std::pair{dp[i],i});
        dp[n]=best.first;
        parent[n]=best.second;
    }
    QuadraticWordWrap out{dp[n],{n}};
    for (I j=n;j;j=parent[j]) out.boundaries.push_back(parent[j]);
    std::reverse(out.boundaries.begin(),out.boundaries.end());
    return out;
}

} // namespace eez::daily
