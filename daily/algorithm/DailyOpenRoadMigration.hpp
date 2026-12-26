#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyOpenRoadMigration.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyOpenRoadMigration.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> daily_open_road_arrivals(std::span<const std::pair<std::int64_t,std::int64_t>> intervals,
        std::span<const std::pair<std::int64_t,std::int64_t>> journeys){
    using namespace transport_detail;int days=size(intervals.size());for(auto [l,r]:intervals)check(l<=r);
    std::vector<int>out;out.reserve(journeys.size());for(auto [x,t]:journeys){
        int day=x==t?0:-1;for(int j=0;j<days&&day==-1;++j){auto [l,r]=intervals[j];if(l<=x&&x<=r){
            x=std::clamp(t,l,r);if(x==t)day=j+1;}}out.push_back(day);}return out;
}
} // namespace eez::daily
