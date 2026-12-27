#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestEligibleRoomId.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestEligibleRoomId.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::int32_t>> nearest_eligible_room_ids(std::vector<std::pair<std::int32_t,std::uint32_t>> rooms,std::span<const std::pair<std::int32_t,std::uint32_t>> query){
    std::set<std::int32_t> ids;for(auto [r,s]:rooms)if(!ids.insert(r).second)throw std::invalid_argument("distinct room ids");ids.clear();
    std::sort(rooms.begin(),rooms.end(),[](auto a,auto b){return a.second>b.second;});std::vector<std::size_t> order(query.size());std::iota(order.begin(),order.end(),std::size_t(0));std::sort(order.begin(),order.end(),[&](auto i,auto j){return query[i].second>query[j].second;});
    std::vector<std::optional<std::int32_t>> out(order.size());std::size_t k=0;for(auto i:order){auto [want,sz]=query[i];while(k<rooms.size()&&rooms[k].second>=sz)ids.insert(rooms[k++].first);
        auto it=ids.lower_bound(want);if(it!=ids.end())out[i]=*it;if(it!=ids.begin()){auto prev=*std::prev(it);if(!out[i]||std::int64_t(want)-prev<=std::int64_t(*out[i])-want)out[i]=prev;}}return out;
}
} // namespace eez::daily
