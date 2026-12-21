#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LengthLimitedPrefixCode.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::daily {
template<class T>
struct LengthLimitedPrefixCode { std::vector<std::size_t> lengths;T weighted_length; };

// Binary package-merge. Returns nullopt when the maximum length is infeasible.
template<class T>
std::optional<LengthLimitedPrefixCode<T>> length_limited_prefix_code(
    std::span<const T> weights,std::size_t max_length) {
    using I=std::size_t;
    const auto n=weights.size();
    for(const auto& w:weights) {
        if(w<T{0}) throw std::invalid_argument("prefix code weights must be nonnegative");
        if constexpr(std::is_floating_point_v<T>)
            if(!std::isfinite(w)) throw std::invalid_argument("nonfinite prefix code weight");
    }
    LengthLimitedPrefixCode<T> out{std::vector<I>(n,0),T{0}};
    if(n<=1) return out;
    if(max_length<static_cast<I>(std::bit_width(n-1))) return std::nullopt;
    if(n>std::numeric_limits<I>::max()/2) throw std::length_error("prefix code alphabet too large");
    const auto add=[](const T& a,const T& b) {
        if constexpr(std::is_integral_v<T>)
            if(a>std::numeric_limits<T>::max()-b) throw std::overflow_error("prefix code weight overflows");
        const T x=a+b;
        if constexpr(std::is_floating_point_v<T>)
            if(!std::isfinite(x)) throw std::overflow_error("prefix code weight overflows");
        return x;
    };
    struct Node { T weight;I left,right; };
    std::vector<Node> nodes;
    for(const auto& w:weights) nodes.push_back({w,0,0});
    std::vector<I> leaves(n);
    std::iota(leaves.begin(),leaves.end(),I{0});
    const auto less=[&](I a,I b) {
        if(nodes[a].weight<nodes[b].weight) return true;
        if(nodes[b].weight<nodes[a].weight) return false;
        return a<b;
    };
    std::sort(leaves.begin(),leaves.end(),less);
    auto list=leaves;
    const auto depth=std::min(max_length,n-1);
    for(I d=1;d<depth;++d) {
        std::vector<I> packages;
        packages.reserve(list.size()/2);
        for(I i=0;i+1<list.size();i+=2) {
            const auto a=list[i],b=list[i+1];
            packages.push_back(nodes.size());
            const auto w=add(nodes[a].weight,nodes[b].weight);
            nodes.push_back({w,a,b});
        }
        list.clear();
        std::merge(leaves.begin(),leaves.end(),packages.begin(),packages.end(),
                   std::back_inserter(list),less);
    }
    if(list.size()<2*n-2) throw std::logic_error("incomplete prefix-code package list");
    list.resize(2*n-2);
    while(!list.empty()) {
        const auto x=list.back();list.pop_back();
        if(x<n) {
            ++out.lengths[x];
            out.weighted_length=add(out.weighted_length,weights[x]);
        } else {
            list.push_back(nodes[x].left);list.push_back(nodes[x].right);
        }
    }
    return out;
}
}  // namespace eez::daily
