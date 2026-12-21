#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedCompositionCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Coefficient s is the number of tuples with sum s and lower[i]<=x[i]<=upper[i].
template<class T>
std::vector<T> bounded_composition_counts(
    std::span<const std::pair<std::size_t,std::size_t>> ranges,std::size_t max_sum) {
    if(max_sum==std::numeric_limits<std::size_t>::max()) throw std::length_error("composition table too long");
    std::size_t base=0;
    bool empty=false;
    for(const auto& [l,r]:ranges) {
        if(l>r) throw std::invalid_argument("reversed composition range");
        if(!empty && l>max_sum-base) empty=true;
        if(!empty) base+=l;
    }
    std::vector<T> answer(max_sum+1,T{0});
    if(empty) return answer;
    const auto cap=max_sum-base;
    std::vector<T> a(cap+1,T{0}),b(cap+1,T{0});
    a[0]=T{1};
    auto hi=std::size_t{0};
    for(const auto& [l,r]:ranges) {
        const auto width=std::min(r-l,cap-hi),next=hi+width;
        const auto limit=std::min(r-l,cap);
        T sum{0};
        for(std::size_t s=0;s<=next;++s) {
            if(s<=hi) sum=sum+a[s];
            if(s>limit && s-limit-1<=hi) sum=sum-a[s-limit-1];
            b[s]=sum;
        }
        a.swap(b);
        hi=next;
    }
    for(std::size_t s=0;s<=hi;++s) answer[base+s]=std::move(a[s]);
    return answer;
}
}  // namespace eez::daily
