#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionedPackageKits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionedPackageKits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::size_t portion_kits(std::span<const std::uint32_t> recipe,const std::vector<std::vector<std::uint32_t>>& packages){
    if(recipe.empty()||recipe.size()!=packages.size())throw std::invalid_argument("ingredients");
    using U=std::uint64_t;using I=std::pair<U,U>;
    std::vector<std::vector<I>> lists(recipe.size());std::vector<std::size_t> pos(recipe.size());
    for(std::size_t i=0;i<recipe.size();++i){
        const U r=recipe[i];if(!r)throw std::invalid_argument("empty portion");
        for(U v:packages[i]){
            U lo=std::max<U>(1,(10*v+11*r-1)/(11*r)),hi=10*v/(9*r);if(lo<=hi)lists[i].emplace_back(lo,hi);
        }
        std::sort(lists[i].begin(),lists[i].end());
    }
    std::size_t answer=0;
    for(;;){
        U bound=1;
        for(std::size_t i=0;i<lists.size();++i){if(pos[i]==lists[i].size())return answer;bound=std::max(bound,lists[i][pos[i]].first);}
        bool discarded=false;
        for(std::size_t i=0;i<lists.size();++i)if(lists[i][pos[i]].second<bound){++pos[i];discarded=true;}
        if(!discarded){for(auto& j:pos)++j;++answer;}
    }
}
} // namespace eez::daily
