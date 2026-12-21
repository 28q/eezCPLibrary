#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/DirichletSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/DirichletSeries.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Index 0 is ignored. (a*b)(k)=sum_{d|k} a(d)b(k/d).
template<class T,class Add,class Multiply>
std::vector<T> dirichlet_product(std::span<const T> a,std::span<const T> b,
                                  const T& zero,Add add,Multiply mul) {
    if(a.size()!=b.size()) throw std::invalid_argument("Dirichlet series length mismatch");
    std::vector<T> c(a.size(),zero);
    if(a.empty()) return c;
    const auto n=a.size()-1;
    for(std::size_t i=1;i<=n;++i)
        for(std::size_t j=1;j<=n/i;++j)
            c[i*j]=add(c[i*j],mul(a[i],b[j]));
    return c;
}

// Left factor a satisfies a*result = delta. inv(a[1]) must be a two-sided inverse.
template<class T,class Inverse>
std::vector<T> dirichlet_inverse(std::span<const T> a,const T& zero,Inverse inv) {
    std::vector<T> b(a.size(),zero);
    if(a.size()<2) return b;
    const auto n=a.size()-1;
    const T q=inv(a[1]);
    b[1]=q;
    for(std::size_t i=1;i<=n;++i){
        if(i>1)b[i]=q*b[i];
        for(std::size_t j=2;j<=n/i;++j)
            b[i*j]=b[i*j]-a[j]*b[i];
    }
    return b;
}

} // namespace eez::daily
