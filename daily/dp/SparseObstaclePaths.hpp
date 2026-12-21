#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SparseObstaclePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Count up/right paths from (0,0) to goal with some lattice vertices forbidden.
template<class Count, class Choose>
Count sparse_obstacle_paths(std::pair<std::uint64_t,std::uint64_t> goal,
        std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked, Choose choose) {
    using Point = std::pair<std::uint64_t,std::uint64_t>;
    const auto [x,y] = goal;
    if (x > std::numeric_limits<std::uint64_t>::max() - y)
        throw std::overflow_error("path length");
    blocked.erase(std::remove_if(blocked.begin(),blocked.end(),[&](Point p) {
        return p.first > x || p.second > y;
    }),blocked.end());
    std::sort(blocked.begin(),blocked.end());
    blocked.erase(std::unique(blocked.begin(),blocked.end()),blocked.end());
    if (!blocked.empty() && (blocked.front() == Point{} || blocked.back() == goal))
        return Count{};
    blocked.push_back(goal);
    const auto paths = [&](Point a,Point b) -> Count {
        const auto dx = b.first - a.first, dy = b.second - a.second;
        return choose(dx+dy,dx);
    };
    std::vector<Count> dp(blocked.size());
    for (std::size_t i=0;i<blocked.size();++i) {
        dp[i]=paths(Point{},blocked[i]);
        for (std::size_t j=0;j<i;++j)
            if (blocked[j].second <= blocked[i].second)
                dp[i]-=dp[j]*paths(blocked[j],blocked[i]);
    }
    return dp.back();
}

} // namespace eez::daily
