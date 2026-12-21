#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSubarrayModulo.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSubarrayModulo.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>

namespace eez::daily {

struct MaximumModuloSubarray {
    std::uint64_t residue;
    std::size_t left,right;
};

inline std::optional<MaximumModuloSubarray> maximum_subarray_modulo(
    std::span<const std::int64_t> a,std::uint64_t modulus) {
    using U=std::uint64_t;
    if(!modulus)throw std::invalid_argument("zero subarray modulus");
    std::map<U,std::size_t> prefix{{0,0}};
    U p=0;
    std::optional<MaximumModuloSubarray> best;
    for(std::size_t i=0;i<a.size();++i){
        const auto value=a[i];
        U x=value<0?(U{0}-U(value))%modulus:U(value)%modulus;
        if(value<0 && x)x=modulus-x;
        p=x>=modulus-p?x-(modulus-p):x+p;
        const auto offer=[&](U residue,std::size_t l){
            MaximumModuloSubarray c{residue,l,i+1};
            if(!best || residue>best->residue ||
                (residue==best->residue && std::tie(c.left,c.right)<std::tie(best->left,best->right)))
                best=c;
        };
        offer(p,0);
        const auto it=prefix.upper_bound(p);
        if(it!=prefix.end())offer(modulus-(it->first-p),it->second);
        prefix.try_emplace(p,i+1);
    }
    return best;
}

} // namespace eez::daily
