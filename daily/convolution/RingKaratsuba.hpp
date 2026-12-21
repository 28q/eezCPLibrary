#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RingKaratsuba.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/RingKaratsuba.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace ring_karatsuba_detail {
template<class R>
std::vector<R> square_size(std::span<const R> a,std::span<const R> b,const R& zero) {
    const auto n=a.size();
    std::vector<R> out(2*n,zero);
    if(n<=32) {
        for(std::size_t i=0;i<n;++i)
            for(std::size_t j=0;j<n;++j) out[i+j]=out[i+j]+a[i]*b[j];
        return out;
    }
    const auto h=n/2;
    auto low=square_size(a.first(h),b.first(h),zero);
    auto high=square_size(a.last(h),b.last(h),zero);
    std::vector<R> x(h,zero),y(h,zero);
    for(std::size_t i=0;i<h;++i) {
        x[i]=a[i]+a[i+h];
        y[i]=b[i]+b[i+h];
    }
    const auto mid=square_size<R>(x,y,zero);
    for(std::size_t i=0;i<n;++i) {
        out[i]=out[i]+low[i];
        out[h+i]=out[h+i]+(mid[i]-low[i]-high[i]);
        out[n+i]=out[n+i]+high[i];
    }
    return out;
}
}  // namespace ring_karatsuba_detail

// Multiplication order is always a[i]*b[j], including for noncommutative rings.
template<class R>
std::vector<R> ring_karatsuba(std::span<const R> a,std::span<const R> b,const R& zero=R{0}) {
    if(a.empty() || b.empty()) return {};
    const auto max=std::vector<R>().max_size();
    if(a.size()>max || b.size()-1>max-a.size()) throw std::length_error("convolution too large");
    const auto shorter=std::min(a.size(),b.size());
    std::vector<R> out(a.size()+b.size()-1,zero);
    if(shorter<=32) {
        for(std::size_t i=0;i<a.size();++i)
            for(std::size_t j=0;j<b.size();++j) out[i+j]=out[i+j]+a[i]*b[j];
        return out;
    }
    if(shorter>std::bit_floor(max/2)) throw std::length_error("Karatsuba padding too large");
    const auto block=std::bit_ceil(shorter);
    const auto small=a.size()<=b.size()?a:b, large=a.size()<=b.size()?b:a;
    const bool small_first=a.size()<=b.size();
    std::vector<R> x(block,zero),y(block,zero);
    std::copy(small.begin(),small.end(),x.begin());
    for(std::size_t i=0;i<large.size();) {
        const auto len=std::min(block,large.size()-i);
        std::fill(y.begin(),y.end(),zero);
        std::copy_n(large.begin()+i,len,y.begin());
        const auto prod=small_first?ring_karatsuba_detail::square_size<R>(x,y,zero)
                                   :ring_karatsuba_detail::square_size<R>(y,x,zero);
        for(std::size_t j=0;j<len+shorter-1;++j) out[i+j]=out[i+j]+prod[j];
        i+=len;
    }
    return out;
}
}  // namespace eez::daily
