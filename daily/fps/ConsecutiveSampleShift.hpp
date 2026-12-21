#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ConsecutiveSampleShift.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Given f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).
template<class T,class Convolution,class Inverse>
std::vector<T> consecutive_sample_shift(std::span<const T> y,const T& c,std::size_t m,
    const T& zero,const T& one,Convolution conv,Inverse inv) {
    const auto n=y.size();
    if(!m||!n)return std::vector<T>(m,zero);
    if(n==1)return std::vector<T>(m,y[0]);
    if(n>std::numeric_limits<std::size_t>::max()-m)
        throw std::length_error("sample-shift length overflows");
    T factorial=one,idx=one;
    for(std::size_t i=1;i<n;++i){
        factorial=factorial*idx;
        idx=idx+one;
    }
    if(factorial==zero)throw std::invalid_argument("sample points must be distinct");
    std::vector<T> invfact(n,one);
    invfact.back()=inv(factorial);
    idx=idx-one;
    const T start=c-idx;
    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}
    std::vector<T> weights(n,zero);
    for(std::size_t i=0;i<n;++i){
        const auto j=n-1-i;
        weights[i]=y[i]*invfact[i]*invfact[j];
        if(j&1)weights[i]=zero-weights[i];
    }
    const auto width=n+m-1;
    std::vector<T> terms(width,zero),reciprocal(width,zero);
    T product=one,t=start;
    for(std::size_t i=0;i<width;++i){
        terms[i]=t;reciprocal[i]=product;
        if(!(t==zero))product=product*t;
        t=t+one;
    }
    product=inv(product);
    for(std::size_t i=width;i-- >0;){
        if(terms[i]==zero)reciprocal[i]=zero;
        else {
            reciprocal[i]=reciprocal[i]*product;
            product=product*terms[i];
        }
    }
    auto sum=conv(weights,reciprocal);
    std::vector<T> values(m,zero);
    product=one;
    std::size_t zeros=0,zero_position=0;
    const auto enter=[&](std::size_t i){
        if(terms[i]==zero){++zeros;zero_position=i;}
        else product=product*terms[i];
    };
    for(std::size_t i=0;i<n;++i)enter(i);
    for(std::size_t j=0;j<m;++j){
        const auto i=n-1+j;
        if(zeros)values[j]=y[i-zero_position];
        else if(i<sum.size())values[j]=sum[i]*product;
        if(j+1<m){
            if(terms[j]==zero)--zeros;
            else product=product*reciprocal[j];
            enter(i+1);
        }
    }
    return values;
}

} // namespace eez::daily
