#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CededBerryBaskets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t after_ceding_largest_baskets(std::span<const std::uint32_t> trees,std::uint32_t k){
    if(!k || k%2)throw std::invalid_argument("positive even basket count required");
    if(trees.empty())return 0;
    using U=std::uint64_t;U best=0,max=*std::max_element(trees.begin(),trees.end());std::vector<std::uint32_t> rem;
    for(U t=1;t<=max;++t){
        U full=0;rem.clear();for(auto v:trees){full=std::min<U>(k,full+v/t);rem.push_back(std::uint32_t(v%t));}
        if(full<k/2)break;
        U score=(full-k/2)*t;
        if(full<k){std::sort(rem.begin(),rem.end(),std::greater<>{});for(std::size_t i=0;i<rem.size() && i<k-full;++i)score+=rem[i];}
        best=std::max(best,score);
    }
    return best;
}
} // namespace eez::daily
