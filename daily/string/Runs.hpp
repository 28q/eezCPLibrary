#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Runs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/Runs.hpp.html

#include "SuffixIndex.hpp"

#include <algorithm>
#include <compare>
#include <concepts>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace eez::daily {

struct Run {
    int period,left,right;
    auto operator<=>(const Run&) const = default;
};

// Longest Lyndon word starting at each position, in the index's symbol order.
inline std::vector<int> lyndon_prefix_lengths(const SuffixIndex& index) {
    const int n=index.size();
    const auto rank=index.inverse_ranks();
    std::vector<int> lengths(n),stack{n}; // sentinel is smaller than any suffix
    for(int i=n;i-- > 0;) {
        while(stack.back()!=n && rank[stack.back()]>rank[i]) stack.pop_back();
        lengths[i]=stack.back()-i;
        stack.push_back(i);
    }
    return lengths;
}

namespace runs_detail {
inline void collect(const SuffixIndex& index,const SuffixIndex& reverse,std::vector<Run>& out) {
    const int n=index.size();
    const auto lengths=lyndon_prefix_lengths(index);
    for(int i=0;i<n;++i) {
        const int p=lengths[i],j=i+p;
        int left=reverse.lce(n-i,n-j),right=index.lce(i,j);
        if(left+right>=p) out.push_back({p,i-left,j+right});
    }
}
template<class Make>
std::vector<Run> enumerate(const SuffixIndex& reverse,Make make_index) {
    std::vector<Run> out;
    collect(make_index(false),reverse,out);
    collect(make_index(true),reverse,out);
    std::sort(out.begin(),out.end());
    out.erase(std::unique(out.begin(),out.end()),out.end());
    return out;
}
} // namespace runs_detail

// Intervals are half-open and use their minimum period. Returned once each,
// sorted by (period,left,right).
inline std::vector<Run> enumerate_runs(std::string_view text) {
    if(text.size()<2) return {};
    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("run index too large");
    std::string reversed(text.rbegin(),text.rend());
    SuffixIndex rev(reversed);
    return runs_detail::enumerate(rev,[&](bool desc){return SuffixIndex(text,desc);});
}

template<std::integral I,std::size_t E>
std::vector<Run> enumerate_runs(std::span<I,E> text) {
    if(text.size()<2) return {};
    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("run index too large");
    using Base=std::remove_cv_t<I>;
    using Value=std::conditional_t<std::is_same_v<Base,bool>,unsigned char,Base>;
    std::vector<Value> reversed;
    reversed.reserve(text.size());
    for(auto i=text.rbegin();i!=text.rend();++i) reversed.push_back(Value(*i));
    SuffixIndex rev{std::span<const Value>(reversed)};
    return runs_detail::enumerate(rev,[&](bool desc){return SuffixIndex(text,desc);});
}

} // namespace eez::daily
