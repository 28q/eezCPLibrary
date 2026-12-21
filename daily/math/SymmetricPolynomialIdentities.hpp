#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SymmetricPolynomialIdentities.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SymmetricPolynomialIdentities.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Elementary and complete coefficients include entry 0=1. Power sums start at p_1.
namespace symmetric_identities_detail {
template<class T>
void require_constant(std::span<const T> e) {
    if(e.empty() || !(e[0]==T{1})) throw std::invalid_argument("elementary coefficients need constant one");
}
}  // namespace symmetric_identities_detail

template<class T>
std::vector<T> power_sums_from_elementary(std::span<const T> e,std::size_t n) {
    symmetric_identities_detail::require_constant(e);
    std::vector<T> p(n,T{0});
    for(std::size_t k=1;k<=n;++k) {
        T v{0};
        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i) {
            const auto term=e[i]*(i==k?static_cast<T>(k):p[k-i-1]);
            v=i%2?v+term:v-term;
        }
        p[k-1]=v;
    }
    return p;
}

template<class T>
std::vector<T> complete_symmetric_from_elementary(std::span<const T> e,std::size_t n) {
    symmetric_identities_detail::require_constant(e);
    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error("symmetric row too large");
    std::vector<T> h(n+1,T{0});
    h[0]=T{1};
    for(std::size_t k=1;k<=n;++k)
        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i)
            h[k]=i%2?h[k]+e[i]*h[k-i]:h[k]-e[i]*h[k-i];
    return h;
}

template<class F>
std::vector<F> elementary_from_power_sums(std::span<const F> p) {
    if(p.size()==std::numeric_limits<std::size_t>::max()) throw std::length_error("symmetric row too large");
    std::vector<F> e(p.size()+1,F{0});
    e[0]=F{1};
    for(std::size_t k=1;k<=p.size();++k) {
        F v{0};
        for(std::size_t i=1;i<=k;++i)
            v=i%2?v+e[k-i]*p[i-1]:v-e[k-i]*p[i-1];
        const auto d=static_cast<F>(k);
        if(d==F{0}) throw std::domain_error("Newton identity denominator is not a unit");
        const F inverse=[&] {
            if constexpr(requires { d.inv(); }) return d.inv();
            else return F{1}/d;
        }();
        if(!(inverse*d==F{1})) throw std::domain_error("Newton identity denominator is not a unit");
        e[k]=v*inverse;
    }
    return e;
}
}  // namespace eez::daily
