#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyLiquidLeveling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyLiquidLeveling.hpp.html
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
inline std::pair<std::uint64_t,std::uint64_t> max_equal_liquid(std::span<const std::uint32_t> volumes,std::uint32_t retained_percent){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max()/100;
    if(volumes.empty()||retained_percent>100)throw std::invalid_argument("liquid inputs");
    if(!retained_percent)return {*std::min_element(volumes.begin(),volumes.end()),1};
    if(volumes.size()>lim)throw std::length_error("container count");
    U sum=0;for(auto v:volumes){if(v>lim-sum)throw std::overflow_error("liquid total");sum+=v;}
    std::vector<std::uint32_t> a(volumes.begin(),volumes.end());std::sort(a.begin(),a.end());U low=0;
    for(std::size_t i=0;;++i){
        U num=100*low+retained_percent*(sum-low),den=100*U(i)+U(retained_percent)*(a.size()-i),q=num/den,r=num%den;
        if((i==0 || a[i-1]<=q) && (i==a.size() || q<a[i] || (q==a[i] && !r))){U g=std::gcd(num,den);return {num/g,den/g};}
        low+=a[i];
    }
}
} // namespace eez::daily
