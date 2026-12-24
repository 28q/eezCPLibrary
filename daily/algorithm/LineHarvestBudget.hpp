#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineHarvestBudget.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineHarvestBudget.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct LineHarvest {
    std::uint64_t amount;
    int first, last;
    bool left_first;
};
inline LineHarvest line_harvest_budget(std::span<const int> x, std::span<const std::uint32_t> mass,
                                       int start, std::int64_t budget) {
    using namespace transport_detail;
    int n = size(x.size());
    check(x.size() == mass.size() && budget >= 0 && std::is_sorted(x.begin(), x.end()));
    using I = std::int64_t;
    int l = 0;
    U sum = 0;
    LineHarvest ans{0, 0, 0, true};
    for (int r = 0; r < n; r++) {
        sum += mass[r];
        while (l <= r) {
            I a = std::max<I>(0, I(start) - x[l]), b = std::max<I>(0, I(x[r]) - start);
            if (a + b + std::min(a, b) <= budget) {
                if (sum > ans.amount)
                    ans = {sum, l, r + 1, a <= b};
                break;
            }
            sum -= mass[l++];
        }
    }
    return ans;
}
} // namespace eez::daily
