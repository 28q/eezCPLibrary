#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndStonePacking.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndStonePacking.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>
namespace eez::daily {
// One move takes a current endpoint and places it strictly between the remaining endpoints.
inline std::pair<std::int64_t, std::int64_t> end_stone_packing(std::vector<int> x) {
    using namespace transport_detail;
    using I = std::int64_t;
    int n = size(x.size());
    check(n >= 3);
    std::sort(x.begin(), x.end());
    check(std::adjacent_find(x.begin(), x.end()) == x.end());
    I low = n;
    for (int l = 0, r = 0; r < n; ++r) {
        while (I(x[r]) - x[l] >= n)
            ++l;
        I count = r - l + 1;
        if (count == n - 1 && I(x[r]) - x[l] == n - 2)
            low = std::min<I>(low, 2);
        else
            low = std::min<I>(low, n - count);
    }
    I high = std::max(I(x[n - 2]) - x[0], I(x[n - 1]) - x[1]) - (n - 2);
    return {low, high};
}
} // namespace eez::daily
