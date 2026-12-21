#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/BinomialTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/BinomialTransform.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// b[n] = sum_{k<=n} C(n,k)*a[k]. Inverse weights the terms by (-1)^(n-k).
template<class T,class Convolution,class Inverse>
std::vector<T> binomial_transform(std::span<const T> a,const T& zero,const T& one,
                                   Convolution conv,Inverse inv,bool inverse=false) {
    const auto n=a.size();
    if(n<=1) return std::vector<T>(a.begin(),a.end());
    std::vector<T> fact(n,one),ifact(n,one),x(n,zero),y(n,zero);
    T i_ring=one;
    for(std::size_t i=1;i<n;++i) {
        fact[i]=fact[i-1]*i_ring;
        i_ring=i_ring+one;
    }
    if(fact.back()==zero) throw std::invalid_argument("nonunit factorial in binomial transform");
    ifact.back()=inv(fact.back());
    i_ring=i_ring-one;
    for(std::size_t i=n-1;i>0;--i){
        ifact[i-1]=ifact[i]*i_ring;
        i_ring=i_ring-one;
    }
    for(std::size_t i=0;i<n;++i){
        x[i]=a[i]*ifact[i];
        y[i]=inverse&&(i&1) ? zero-ifact[i] : ifact[i];
    }
    auto p=conv(x,y);
    for(std::size_t i=0;i<n;++i) x[i]=i<p.size() ? p[i]*fact[i] : zero;
    return x;
}

} // namespace eez::daily
