#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickLadderClimb.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickLadderClimb.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
namespace eez::daily {
struct BrickLadderPlan {
    int furthest;
    std::vector<int> ladder_edges;
};
inline BrickLadderPlan brick_ladder_climb(std::span<const int> height, std::uint64_t bricks,
                                          int ladders) {
    using namespace transport_detail;
    int n = size(height.size());
    check(n > 0 && ladders >= 0);
    using E = std::pair<U, int>;
    std::priority_queue<E, std::vector<E>, std::greater<E>> q;
    int stop = n - 1;
    for (int i = 0; i + 1 < n; ++i) {
        auto delta = std::int64_t(height[i + 1]) - height[i];
        if (delta <= 0)
            continue;
        E e{U(delta), i};
        if (q.size() < std::size_t(ladders))
            q.push(e);
        else if (!q.empty() && q.top().first < e.first) {
            if (q.top().first > bricks) {
                stop = i;
                break;
            }
            bricks -= q.top().first;
            q.pop();
            q.push(e);
        } else {
            if (e.first > bricks) {
                stop = i;
                break;
            }
            bricks -= e.first;
        }
    }
    BrickLadderPlan ans{stop, {}};
    while (!q.empty()) {
        ans.ladder_edges.push_back(q.top().second);
        q.pop();
    }
    std::sort(ans.ladder_edges.begin(), ans.ladder_edges.end());
    return ans;
}
} // namespace eez::daily
