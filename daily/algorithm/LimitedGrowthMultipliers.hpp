#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedGrowthMultipliers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedGrowthMultipliers.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {
inline std::size_t max_three_boost_absorptions(std::uint32_t initial,std::span<const std::uint32_t> masses){
    std::vector<std::uint32_t> a(masses.begin(),masses.end());std::sort(a.begin(),a.end());if(a.empty())return 0;
    using U=std::uint64_t;const U cap=U(a.back())+1;std::size_t best=0;
    for(unsigned triple=0;triple<3;++triple){U strength=initial;std::size_t i=0;unsigned used=0;
        while(i<a.size()){if(strength>a[i]){strength=std::min(cap,strength+a[i]/2);++i;}
            else if(used<3){strength=std::min(cap,strength*(used==triple?3:2));++used;}else break;}
        best=std::max(best,i);}
    return best;
}
} // namespace eez::daily
