#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactFixedSizeMixture.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactFixedSizeMixture.hpp.html
#include "../math/RationalCompare.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ExactMixture{std::uint64_t numerator,denominator;std::vector<std::size_t> indices;};
inline ExactMixture best_fixed_size_mixture(std::span<const std::pair<std::uint32_t,std::uint32_t>> items,std::size_t k){
    using I=std::int64_t;constexpr I limit=std::numeric_limits<I>::max()/100;if(!k||k>items.size())throw std::invalid_argument("mixture count");
    I total=0;for(auto [w,p]:items){if(!w||p>100)throw std::invalid_argument("weight or percent");if(w>limit-total)throw std::overflow_error("mixture total mass");total+=w;}
    std::vector<std::size_t> ids(items.size());std::iota(ids.begin(),ids.end(),std::size_t{0});I num=0,den=1;
    for(;;){
        auto score=[&](auto i,auto j){auto [wi,pi]=items[i];auto [wj,pj]=items[j];I dw=I(wi)-wj,dv=I(wi)*pi-I(wj)*pj;
            int sign=dw==0?(dv>0)-(dv<0):rational_compare(dv,dw,num,den)*(dw>0?1:-1);
            return sign==0?i<j:sign>0;};
        std::sort(ids.begin(),ids.end(),score);I a=0,b=0;for(std::size_t h=0;h<k;++h){auto [w,p]=items[ids[h]];a+=I(w)*p;b+=w;}
        auto g=std::gcd(a,b);a/=g;b/=g;
        if(a==num && b==den){ids.resize(k);return {std::uint64_t(a),std::uint64_t(b),std::move(ids)};}
        num=a;den=b;
    }
}
} // namespace eez::daily
