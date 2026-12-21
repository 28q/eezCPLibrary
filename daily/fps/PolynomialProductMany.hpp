#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialProductMany.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialProductMany.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The coefficient ring must be commutative: factors may be reordered.
template<class F,class Multiply>
std::vector<F> polynomial_product_many(std::vector<std::vector<F>> factors,Multiply multiply,
    std::size_t limit=std::numeric_limits<std::size_t>::max()) {
    using Poly=std::vector<F>;
    if(!limit) return {};
    F scale{1};
    std::multimap<std::size_t,Poly> pending;
    for(auto& f:factors) {
        if(f.empty()) return {};
        if(f.size()>limit) f.resize(limit);
        if(f.size()==1) scale=scale*f[0];
        else pending.emplace(f.size(),std::move(f));
    }
    if(pending.empty()) return {scale};
    while(pending.size()>1) {
        auto a=pending.extract(pending.begin()),b=pending.extract(pending.begin());
        const auto as=a.key(),bs=b.key();
        if(as>std::numeric_limits<std::size_t>::max()-(bs-1))
            throw std::length_error("polynomial product size overflows");
        auto c=multiply(a.mapped(),b.mapped());
        // Trailing zeroes may be omitted by the supplied multiplier.
        c.resize(std::min(limit,as+bs-1),F{0});
        const auto size=c.size();
        pending.emplace(size,std::move(c));
    }
    auto p=std::move(pending.begin()->second);
    if(!(scale==F{1})) for(auto& x:p) x=x*scale;
    return p;
}
}  // namespace eez::daily
