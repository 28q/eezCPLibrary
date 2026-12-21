#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/EulerianNumbers.hpp
// https://28q.github.io/eezCPLibrary/daily/math/EulerianNumbers.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Entry k counts permutations of n elements with exactly k descents.
template<class T>
std::vector<T> eulerian_numbers(std::size_t n) {
    if(!n) return {T{1}};
    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error("Eulerian row too large");
    std::vector<T> a(n,T{0});
    a[0]=T{1};
    for(std::size_t i=2;i<=n;++i)
        for(auto k=i;k-- >1;)
            a[k]=static_cast<T>(k+1)*a[k]+static_cast<T>(i-k)*a[k-1];
    return a;
}

// A(n,k) is coefficient k+1 of (1-x)^(n+1) * sum_{j>=0} j^n*x^j.
template<class F,class Multiply>
std::vector<F> eulerian_numbers_fast(std::size_t n,Multiply multiply) {
    if(!n) return {F{1}};
    if(n>std::numeric_limits<std::size_t>::max()-2) throw std::length_error("Eulerian row too large");
    const auto inv=[](F x) {
        if(x==F{0}) throw std::domain_error("Eulerian factorial is not a unit");
        const F y=[&] {
            if constexpr(requires { x.inv(); }) return x.inv();
            else return F{1}/x;
        }();
        if(!(x*y==F{1})) throw std::domain_error("Eulerian factorial is not a unit");
        return y;
    };
    std::vector<F> fac(n+2,F{1}),ifac(n+2),a(n+1),b(n+1);
    for(std::size_t i=1;i<fac.size();++i) fac[i]=fac[i-1]*static_cast<F>(i);
    ifac.back()=inv(fac.back());
    for(auto i=n+1;i>0;--i) ifac[i-1]=ifac[i]*static_cast<F>(i);
    for(std::size_t i=0;i<=n;++i) {
        const auto choose=fac.back()*ifac[i]*ifac[n+1-i];
        a[i]=i%2?F{0}-choose:choose;
        F x=static_cast<F>(i),r{1};
        for(auto k=n;k;) {
            if(k&1) r=r*x;
            k>>=1;
            if(k) x=x*x;
        }
        b[i]=r;
    }
    auto z=multiply(a,b);
    z.resize(n+1,F{0});
    std::vector<F> out(z.begin()+1,z.end());
    return out;
}
}  // namespace eez::daily
