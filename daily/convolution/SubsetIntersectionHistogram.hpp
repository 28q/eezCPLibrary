#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/SubsetIntersectionHistogram.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/SubsetIntersectionHistogram.hpp.html
#include "../dp/SubsetZeta.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Histogram by |A intersect B|, or |A union B| if by_union is true.
template<class T>
std::vector<T> subset_intersection_histogram(std::vector<T> a,std::vector<T> b,bool by_union=false) {
    if(a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))
        throw std::invalid_argument("invalid subset histogram dimensions");
    if(a.empty()) return {};
    const auto d=static_cast<std::size_t>(std::countr_zero(a.size()));
    subset_zeta(a,!by_union);
    subset_zeta(b,!by_union);
    std::vector<T> moments(d+1,T{0}),choose(d+1,T{0});
    for(std::size_t i=0;i<a.size();++i) {
        const auto rank=static_cast<std::size_t>(std::popcount(i));
        auto& r=moments[by_union?d-rank:rank];
        r=r+a[i]*b[i];
    }
    choose[0]=T{1};
    for(std::size_t i=1;i<=d;++i)
        for(auto j=i;j>0;--j) choose[j]=choose[j]+choose[j-1];
    // moments[j] = sum_{i>=j} C(i,j)*histogram[i].
    for(auto i=d;i>0;--i) {
        for(std::size_t j=0;j<i;++j) moments[j]=moments[j]-choose[j]*moments[i];
        for(std::size_t j=1;j<i;++j) choose[j]=choose[j]-choose[j-1];
    }
    if(by_union) std::reverse(moments.begin(),moments.end());
    return moments;
}
}  // namespace eez::daily
