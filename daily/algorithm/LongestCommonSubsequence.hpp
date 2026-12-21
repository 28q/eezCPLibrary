#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace eez::daily {

namespace lcs_detail {
using Indices = std::vector<std::pair<std::size_t,std::size_t>>;
// Prefix lengths against the shorter sequence; backward scans compute suffixes.
template<class Match>
std::vector<std::size_t> row(std::size_t l, std::size_t r, std::size_t p, std::size_t q,
                             bool backward, Match& match) {
    std::vector<std::size_t> d(q-p+1);
    for (std::size_t i=0; i<r-l; ++i) {
        std::size_t diag=0;
        for (std::size_t j=0; j<q-p; ++j) {
            auto old=d[j+1];
            d[j+1] = match(backward?r-1-i:l+i, backward?q-1-j:p+j) ? diag+1 : std::max(d[j],old);
            diag=old;
        }
    }
    return d;
}
template<class Match>
Indices witness(std::size_t n, std::size_t m, Match match, bool swap_axes) {
    Indices out;
    auto add=[&](auto i, auto j){ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j); };
    auto rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t p, std::size_t q)->void {
        if (l==r || p==q) return;
        if (r-l==1) { for (auto j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }
        if (q-p==1) { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break; } return; }
        const auto mid=l+(r-l)/2;
        std::size_t split=0;
        {
            auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);
            for (std::size_t j=1;j<=q-p;++j)
                if (left[j]+right[q-p-j] > left[split]+right[q-p-split]) split=j;
        }
        self(self,l,mid,p,p+split); self(self,mid,r,p+split,q);
    };
    rec(rec,0,n,0,m);
    return out;
}
} // namespace lcs_detail

template<class A, class B, class Eq=std::equal_to<>>
std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {
    const std::size_t n=a.size(), m=b.size();
    if (n==0 || m==0) return 0;
    bool swap_axes=n<m;
    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};
    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();
}
template<class A, class B, class Eq=std::equal_to<>>
std::vector<std::pair<std::size_t,std::size_t>> lcs_indices(const A& a, const B& b, Eq eq={}) {
    const std::size_t n=a.size(), m=b.size();
    bool swap_axes=n<m;
    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};
    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);
}

} // namespace eez::daily
