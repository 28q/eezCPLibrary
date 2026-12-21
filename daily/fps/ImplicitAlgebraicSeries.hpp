#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ImplicitAlgebraicSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ImplicitAlgebraicSeries.hpp.html
#include "FormalPowerSeries.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Find y(x) with y(0)=constant and sum_j coeff[j](x)*y(x)^j=0.
// The derivative with respect to y at (0,constant) must be a unit.
template<class F,class Conv>
std::vector<F> implicit_algebraic_series(
    FormalPowerSeries<F,Conv>& ops,const std::vector<std::vector<F>>& coeff,F constant,
    std::size_t n) {
    using Poly=std::vector<F>;
    if(!n) return {};
    F value{0}, derivative{0};
    for(auto j=coeff.size();j-- >0;) {
        derivative=derivative*constant+value;
        value=value*constant+(coeff[j].empty()?F{0}:coeff[j][0]);
    }
    if(!(value==F{0})) throw std::invalid_argument("specified constant is not a root");
    (void)ops.inverse(Poly{derivative},1);
    Poly y{constant};
    while(y.size()<n) {
        const auto m=y.size()+std::min(y.size(),n-y.size());
        Poly f,d;
        for(auto j=coeff.size();j-- >0;) {
            d=ops.multiply(d,y,m);
            for(std::size_t i=0;i<f.size();++i) d[i]=d[i]+f[i];
            f=ops.multiply(f,y,m);
            for(std::size_t i=0;i<std::min(m,coeff[j].size());++i) f[i]=f[i]+coeff[j][i];
        }
        const auto correction=ops.multiply(f,ops.inverse(d,m),m);
        y.resize(m,F{0});
        for(std::size_t i=0;i<m;++i) y[i]=y[i]-correction[i];
    }
    return y;
}
}  // namespace eez::daily
