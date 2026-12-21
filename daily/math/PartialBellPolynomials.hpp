#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PartialBellPolynomials.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html
#include "../fps/FormalPowerSeries.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// table[m][k] counts weighted partitions of m labels into exactly k blocks.
// weights[j-1] is the multiplicative weight for a block of size j.
template<class T>
std::vector<std::vector<T>> partial_bell_polynomials(std::span<const T> weights,
    std::size_t n,std::size_t max_blocks) {
    if(n==std::numeric_limits<std::size_t>::max() ||
       max_blocks==std::numeric_limits<std::size_t>::max())
        throw std::length_error("Bell table too large");
    std::vector<std::vector<T>> out(n+1,std::vector<T>(max_blocks+1,T{0}));
    out[0][0]=T{1};
    if(!max_blocks || !n || weights.empty()) return out;
    const auto cap=weights.size()<n?weights.size():n;
    std::vector<T> choose(cap,T{0});
    choose[0]=T{1};
    for(std::size_t m=1;m<=n;++m) {
        const auto jm=m<cap?m:cap,km=m<max_blocks?m:max_blocks;
        for(std::size_t j=1;j<=jm;++j) {
            const auto w=choose[j-1]*weights[j-1];
            const auto lim=km<m-j+1?km:m-j+1;
            for(std::size_t k=1;k<=lim;++k)
                out[m][k]=out[m][k]+w*out[m-j][k-1];
        }
        const auto next=m<cap?m:cap-1;
        for(auto j=next;j>0;--j) choose[j]=choose[j]+choose[j-1];
    }
    return out;
}
// Coefficients for sizes 0..n and exactly k blocks via (sum w[j]*x^j/j!)^k / k!.
template<class F,class Conv>
std::vector<F> partial_bell_column(std::span<const F> weights,std::size_t n,std::size_t k,
                                  FormalPowerSeries<F,Conv>& fps) {
    static_assert(std::numeric_limits<std::size_t>::digits<=64);
    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error("Bell column too large");
    if(!k || k>n || weights.empty()) {
        std::vector<F> out(n+1,F{0});
        if(!k) out[0]=F{1};
        return out;
    }
    std::vector<F> inv_factorial(n+1,F{1});
    F fact{1};
    for(std::size_t j=1;j<=n;++j) fact=fact*static_cast<F>(j);
    inv_factorial[n]=fps.inverse(std::vector<F>{fact},1)[0];
    for(auto j=n;j>0;--j) inv_factorial[j-1]=inv_factorial[j]*static_cast<F>(j);
    std::vector<F> egf(std::min(weights.size(),n)+1,F{0});
    for(std::size_t j=1;j<egf.size();++j) egf[j]=weights[j-1]*inv_factorial[j];
    auto out=fps.power(egf,static_cast<std::uint64_t>(k),n+1);
    fact=F{1};
    for(std::size_t j=0;j<=n;++j) {
        if(j) fact=fact*static_cast<F>(j);
        out[j]=out[j]*fact*inv_factorial[k];
    }
    return out;
}
}  // namespace eez::daily
