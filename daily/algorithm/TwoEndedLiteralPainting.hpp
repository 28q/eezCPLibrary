#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedLiteralPainting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedLiteralPainting.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct TwoEndedPaintStroke {std::size_t left,right; int color;};
// One operation paints a complete prefix or a complete suffix in one literal color.
inline std::optional<std::vector<TwoEndedPaintStroke>> two_ended_literal_painting(
        std::span<const int> p,std::span<const int> q) {
    if (p.size()!=q.size()) return std::nullopt;
    const auto n=p.size();
    std::vector<std::size_t> prefix(n+1),suffix(n+1);
    for (std::size_t i=0;i<n;++i) prefix[i+1]=prefix[i]+(!i || q[i]!=q[i-1]);
    for (std::size_t i=n;i--;) suffix[i]=suffix[i+1]+(i+1==n || q[i]!=q[i+1]);
    std::size_t L=n,R=n,best=prefix[n];
    for (std::size_t i=0;i<n;) {
        if (p[i]!=q[i]) { ++i; continue; }
        const auto l=i;
        do {++i;} while(i<n && p[i]==q[i]);
        if (prefix[l]+suffix[i]<best) {best=prefix[l]+suffix[i];L=l;R=i;}
    }
    std::vector<TwoEndedPaintStroke> out;
    for (std::size_t i=L;i;) {
        const auto r=i; const int c=q[--i];
        while(i && q[i-1]==c) --i;
        out.push_back({0,r,c});
    }
    for (std::size_t i=R;i<n;) {
        const auto l=i; const int c=q[i++];
        while(i<n && q[i]==c) ++i;
        out.push_back({l,n,c});
    }
    return out;
}
}  // namespace eez::daily
