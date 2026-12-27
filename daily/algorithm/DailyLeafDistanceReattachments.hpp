#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyLeafDistanceReattachments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyLeafDistanceReattachments.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct DailyLeafDistanceReattachments {
    struct Day {int leaf,before,after;};struct Plan {std::vector<std::pair<int,int>> edges;std::vector<Day> days;};
    static Plan build(int n,const std::vector<int>& distances) {
        using namespace transport_detail;check(n>=3);Plan p;for(int i=1;i<n;++i)p.edges.emplace_back(i-1,i);
        int attached=n-2;for(int d:distances){check(d>=2&&d<n);if(attached==d-1)p.days.push_back({-1,-1,-1});
            else {p.days.push_back({n-1,attached,d-1});attached=d-1;}}
        return p;
    }
};
} // namespace eez::daily
