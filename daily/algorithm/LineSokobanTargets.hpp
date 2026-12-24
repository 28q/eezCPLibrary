#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSokobanTargets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineSokobanTargets.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// The player starts at 0, pushes a whole consecutive line of boxes, and cannot pull.
inline int line_sokoban_targets(std::span<const std::int32_t> boxes,
                                std::span<const std::int32_t> targets) {
    using namespace transport_detail;
    using I = std::int64_t;
    size(boxes.size());
    size(targets.size());
    std::vector<I> a[2], b[2];
    auto collect = [](auto s, auto &sides) {
        for (auto x : s) {
            check(x != 0);
            sides[x > 0].push_back(x > 0 ? I(x) : -I(x));
        }
        for (auto &v : sides) {
            std::sort(v.begin(), v.end());
            check(std::adjacent_find(v.begin(), v.end()) == v.end());
        }
    };
    collect(boxes, a);
    collect(targets, b);
    int answer = 0;
    for (int side = 0; side < 2; ++side) {
        auto &p = a[side];
        auto &q = b[side];
        std::vector<int> suffix(q.size() + 1);
        for (std::size_t i = q.size(); i--;)
            suffix[i] = suffix[i + 1] + std::binary_search(p.begin(), p.end(), q[i]);
        int best = suffix[0];
        for (std::size_t i = 0; i < q.size(); ++i) {
            I cnt = std::upper_bound(p.begin(), p.end(), q[i]) - p.begin();
            auto l = std::lower_bound(q.begin(), q.begin() + i + 1, q[i] - cnt + 1);
            best = std::max(best, int(q.begin() + i + 1 - l) + suffix[i + 1]);
        }
        answer += best;
    }
    return answer;
}
} // namespace eez::daily
