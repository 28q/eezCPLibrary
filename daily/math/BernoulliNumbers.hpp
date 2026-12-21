#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernoulliNumbers.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

namespace bernoulli_detail {
template<class F>
F divide(const F& x,const F& y) {
    if constexpr(requires { x/y; }) return x/y;
    else return x*y.inv();
}
}  // namespace bernoulli_detail

// Inv inverts the provided ordinary power series through n coefficients.
template<class F,class Inv>
std::vector<F> bernoulli_numbers(std::size_t n,Inv inv) {
    if(!n) return {};
    if(n==std::numeric_limits<std::size_t>::max())
        throw std::length_error("Bernoulli coefficient count too large");
    F fact{1};
    for(std::size_t i=2;i<=n;++i) fact=fact*static_cast<F>(i);
    if(fact==F{0}) throw std::invalid_argument("need invertible n!");
    std::vector<F> f(n,F{0});
    F inverse=bernoulli_detail::divide(F{1},fact);
    for(auto i=n;i>0;--i) {
        f[i-1]=inverse;
        inverse=inverse*static_cast<F>(i);
    }
    auto a=inv(f,n);
    if(a.size()!=n) throw std::invalid_argument("FPS inverse returned wrong length");
    fact=F{1};
    for(std::size_t i=1;i<n;++i) {
        fact=fact*static_cast<F>(i);
        a[i]=a[i]*fact;
    }
    return a;
}

// Faulhaber query sum_{i=0}^{n-1} i^k; B is an ordinary Bernoulli table.
template<class F>
F bernoulli_power_sum(F n,std::size_t k,const std::vector<F>& b) {
    if(k>=b.size()) throw std::invalid_argument("Bernoulli table too short");
    F choose{1}, acc{0};
    for(std::size_t i=0;i<=k;++i) {
        acc=acc*n+choose*b[i];
        if(i<k) {
            const auto den=static_cast<F>(i+1);
            if(den==F{0}) throw std::invalid_argument("nonunit Faulhaber denominator");
            choose=bernoulli_detail::divide(choose*static_cast<F>(k+1-i),den);
        }
    }
    const auto den=static_cast<F>(k+1);
    if(den==F{0}) throw std::invalid_argument("nonunit Faulhaber denominator");
    return bernoulli_detail::divide(acc*n,den);
}
}  // namespace eez::daily
