#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalUrnRace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalUrnRace.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<long double> proportional_urn_race(std::array<unsigned,3> count,unsigned limit){
    if(!limit||limit>150)throw std::invalid_argument("positive limit <=150");
    auto [a,b,c]=count;if(std::max({a,b,c})>=limit)return 0.L;if(!a&&!b&&!c)return std::nullopt;
    std::size_t w=limit+1;std::vector<long double> next(w*w),cur(w*w);
    for(unsigned i=limit;i-->a;){for(unsigned j=limit;j-->b;)for(unsigned k=limit;k-->c;){auto h=j*w+k;
        cur[h]=1+(next[h]*i+cur[h+w]*j+cur[h+1]*k)/(i+j+k);}
        next.swap(cur);}return next[b*w+c];
}
} // namespace eez::daily
