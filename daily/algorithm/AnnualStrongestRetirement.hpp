#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnnualStrongestRetirement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AnnualStrongestRetirement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::size_t>> annual_strongest_retirement(std::span<const std::pair<std::int32_t,std::int32_t>> entrants,std::int32_t first_year,std::uint32_t years){
    using P=std::pair<std::int32_t,std::size_t>;auto cmp=[](P a,P b){return a.first!=b.first?a.first<b.first:a.second>b.second;};std::priority_queue<P,std::vector<P>,decltype(cmp)> h(cmp);
    std::vector<std::size_t> id;for(std::size_t i=0;i<entrants.size();++i){if(entrants[i].first<first_year)throw std::invalid_argument("entry before first season");id.push_back(i);}
    std::sort(id.begin(),id.end(),[&](auto i,auto j){return entrants[i].first<entrants[j].first;});std::vector<std::optional<std::size_t>> out(years);std::size_t pos=0;
    for(std::uint32_t t=0;t<years;++t){auto y=std::int64_t(first_year)+t;while(pos<id.size()&&entrants[id[pos]].first<=y){auto j=id[pos++];h.emplace(entrants[j].second,j);}if(!h.empty()){out[t]=h.top().second;h.pop();}}return out;
}
} // namespace eez::daily
