#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneValueDual.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail {
using I = __int128_t;
using Span = std::span<const std::int64_t>;

// The differences of the reversed, complemented cumulative counts are the
// value frequencies in descending order; a gap contributes a run of zeros.
inline int inverse_drops(Span a) {
    int prev=-1,drops=0;
    const auto add=[&](int x) {
        drops+=prev>=0 && prev<x;
        prev=x;
    };
    for(int i=0,n=int(a.size());i<n;){
        int j=i+1;
        while(j<n && a[j]==a[i])++j;
        if(i) {
            if(I(a[i])-a[i-1]>1)add(0);
            add(j-i);
            if(drops>4)return 5;
        }
        i=j;
    }
    return drops;
}

inline std::vector<std::int64_t> inverse_curve(Span a,int scale) {
    std::vector<std::int64_t> g(scale+1);
    int j=int(a.size())-1;
    for(int v=scale;v>=0;--v) {
        const auto t=std::int64_t(I(a.front())+v);
        while(a[j]>t)--j;
        g[scale-v]=int(a.size())-1-j;
    }
    return g;
}

} // namespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail
