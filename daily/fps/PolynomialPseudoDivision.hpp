#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPseudoDivision.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPseudoDivision.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct PolynomialPseudoDivision {
    T scale;
    std::vector<T> quotient, remainder;
};

// Computes scale*A = B*quotient + remainder without dividing by lead(B).
// Coefficients ascend, trailing zero coefficients are removed.
template<class T>
PolynomialPseudoDivision<T> polynomial_pseudo_divide(
    std::vector<T> a,std::vector<T> b,const T& zero,const T& one) {
    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero) p.pop_back(); };
    trim(a); trim(b);
    if(b.empty()) throw std::invalid_argument("zero polynomial divisor");
    if(a.size()<b.size()) return {one,{},std::move(a)};
    const auto count=a.size()-b.size()+1;
    const T lead=b.back();
    T scale=one;
    std::vector<T> q(count,zero);
    for(std::size_t i=count;i-- >0;){
        const T c=a.back();
        scale=scale*lead;
        for(std::size_t j=i+1;j<count;++j) q[j]=q[j]*lead;
        q[i]=c;
        for(auto& x:a) x=x*lead;
        for(std::size_t j=0;j<b.size();++j) a[i+j]=a[i+j]-c*b[j];
        a.pop_back();
    }
    trim(q); trim(a);
    return {scale,std::move(q),std::move(a)};
}

} // namespace eez::daily
