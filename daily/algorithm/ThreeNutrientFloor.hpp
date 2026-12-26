#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNutrientFloor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNutrientFloor.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct NutrientFood{std::uint8_t kind;std::uint32_t cost,amount;};
inline std::uint64_t three_nutrient_floor(std::span<const NutrientFood> foods,std::uint32_t budget){
    using U=std::uint64_t;if(foods.size()>std::numeric_limits<std::uint32_t>::max()||U(budget)+1>std::numeric_limits<std::size_t>::max())throw std::length_error("food table");
    std::array<std::vector<U>,3> table;for(auto&v:table)v.assign(std::size_t(budget)+1,0);
    for(auto f:foods){if(f.kind>=3)throw std::out_of_range("nutrition kind");auto&v=table[f.kind];if(f.cost>budget)continue;
        for(std::size_t j=v.size();j-->f.cost;)v[j]=std::max(v[j],v[j-f.cost]+f.amount);}
    U hi=std::min({table[0].back(),table[1].back(),table[2].back()}),lo=0;
    while(lo<hi){U diff=hi-lo,v=lo+diff/2+diff%2,cost=0;for(auto const&t:table)cost+=U(std::lower_bound(t.begin(),t.end(),v)-t.begin());if(cost<=budget)lo=v;else hi=v-1;}
    return lo;
}
} // namespace eez::daily
