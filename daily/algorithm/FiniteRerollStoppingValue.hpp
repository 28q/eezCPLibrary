#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteRerollStoppingValue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteRerollStoppingValue.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<long double> finite_reroll_values(std::vector<std::int32_t> scores,std::size_t throws){
    if(scores.empty())throw std::invalid_argument("nonempty die");
    std::sort(scores.begin(),scores.end());std::vector<long double> suffix(scores.size()+1);for(auto i=scores.size();i;--i)suffix[i-1]=suffix[i]+scores[i-1];
    std::vector<long double> value;value.reserve(throws);if(!throws)return value;value.push_back(suffix[0]/scores.size());
    while(value.size()<throws){auto v=value.back();auto k=std::size_t(std::upper_bound(scores.begin(),scores.end(),v)-scores.begin());value.push_back((v*k+suffix[k])/scores.size());}
    return value;
}
} // namespace eez::daily
