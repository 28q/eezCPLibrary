#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ArithmeticSubsequenceCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

// Entries are counts by length; subsequences at different positions are distinct.
template<class T>
std::vector<T> arithmetic_subsequence_counts(std::span<const std::int64_t> values) {
    using I=std::size_t;
    struct Edge { bool negative;std::uint64_t magnitude;I to,from; };
    const auto n=values.size();
    if(n==std::numeric_limits<I>::max()) throw std::length_error("arithmetic sequence too long");
    std::vector<T> out(n+1,T{0});
    out[0]=T{1};
    if(!n) return out;
    std::vector<Edge> edges;
    for(I i=0;i<n;++i) {
        out[1]=out[1]+T{1};
        for(I j=0;j<i;++j) {
            const auto a=values[i],b=values[j];
            const auto x=static_cast<std::uint64_t>(a),y=static_cast<std::uint64_t>(b);
            edges.push_back({a<b,a<b?y-x:x-y,i,j});
        }
    }
    std::sort(edges.begin(),edges.end(),[](const Edge& a,const Edge& b) {
        return std::tie(a.negative,a.magnitude,a.to,a.from)<std::tie(b.negative,b.magnitude,b.to,b.from);
    });
    std::vector<std::vector<T>> ways(n);
    std::vector<I> active;
    for(I l=0;l<edges.size();) {
        I r=l;
        for(;r<edges.size() && edges[r].negative==edges[l].negative &&
             edges[r].magnitude==edges[l].magnitude;++r) {
            const auto i=edges[r].to,j=edges[r].from;
            auto& to=ways[i];
            const auto& from=ways[j];
            if(to.empty()) active.push_back(i);
            const auto size=std::max<I>(3,from.size()+1);
            if(to.size()<size) to.resize(size,T{0});
            to[2]=to[2]+T{1};
            out[2]=out[2]+T{1};
            for(I k=2;k<from.size();++k) {
                to[k+1]=to[k+1]+from[k];
                out[k+1]=out[k+1]+from[k];
            }
        }
        for(auto i:active) ways[i].clear();
        active.clear();l=r;
    }
    return out;
}
}  // namespace eez::daily
