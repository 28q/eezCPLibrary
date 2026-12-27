#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadSignRemoval.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadSignRemoval.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct SignRemovalPlan {
    std::uint64_t time;
    std::vector<int> kept;
};
inline SignRemovalPlan road_sign_removal(std::span<const int> pos,
                                         std::span<const std::uint32_t> minutes, int length, int k,
                                         std::size_t budget = 10000000) {
    using namespace transport_detail;
    int n = size(pos.size());
    check(n > 0 && pos.size() == minutes.size() && pos[0] == 0 && length > pos.back() && k >= 0);
    for (int i = 1; i < n; ++i)
        check(pos[i - 1] < pos[i]);
    k = std::min(k, n - 1);
    if (std::size_t(n) + 1 > budget / (std::size_t(k) + 1))
        throw std::length_error("sign budget");
    U inf = ~U(0);
    std::vector<std::vector<U>> d(n + 1, std::vector<U>(k + 1, inf));
    std::vector<std::vector<int>> prev(n + 1, std::vector<int>(k + 1, -1));
    d[0][0] = 0;
    for (int j = 1; j <= n; ++j)
        for (int i = j - 1; i >= 0 && j - i - 1 <= k; --i) {
            int erased = j - i - 1;
            U fee = U((j == n ? length : pos[j]) - pos[i]) * minutes[i];
            for (int x = 0; x + erased <= k; ++x)
                if (d[i][x] != inf && d[i][x] + fee < d[j][x + erased]) {
                    d[j][x + erased] = d[i][x] + fee;
                    prev[j][x + erased] = i;
                }
        }
    int x = int(std::min_element(d[n].begin(), d[n].end()) - d[n].begin());
    SignRemovalPlan ans{d[n][x], {}};
    int j = n;
    while (j) {
        int i = prev[j][x];
        ans.kept.push_back(i);
        x -= j - i - 1;
        j = i;
    }
    std::reverse(ans.kept.begin(), ans.kept.end());
    return ans;
}
} // namespace eez::daily
