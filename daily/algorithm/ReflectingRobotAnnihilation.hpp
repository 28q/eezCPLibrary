#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingRobotAnnihilation.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingRobotAnnihilation.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
namespace eez::daily {
// Integer-time annihilation only, at equal integer positions; a between-instant crossing is NOT a
// collision.
inline std::vector<std::int64_t> reflecting_robot_annihilation(int width, std::span<const int> x,
                                                               std::span<const int> right) {
    using namespace transport_detail;
    int n = size(x.size());
    check(width > 0 && right.size() == x.size());
    bits(right);
    std::vector<int> ord(n);
    std::iota(ord.begin(), ord.end(), 0);
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return x[a] < x[b]; });
    std::vector<int> st[2];
    std::vector<std::int64_t> ans(n, -1);
    using I = std::int64_t;
    auto pair = [&](int a, int b, I t) { ans[a] = ans[b] = t; };
    for (int j = 0; j < n; ++j) {
        int i = ord[j];
        check(x[i] > 0 && x[i] < width && (!j || x[i] != x[ord[j - 1]]));
        auto &s = st[x[i] % 2];
        if (!right[i] && !s.empty() && right[s.back()]) {
            int a = s.back();
            s.pop_back();
            pair(a, i, (I(x[i]) - x[a]) / 2);
        } else
            s.push_back(i);
    }
    for (auto &s : st) {
        std::size_t l = 0, r = s.size();
        while (l + 1 < r && !right[s[l + 1]]) {
            int a = s[l], b = s[l + 1];
            pair(a, b, (I(x[a]) + x[b]) / 2);
            l += 2;
        }
        while (l + 1 < r && right[s[r - 2]]) {
            int a = s[r - 2], b = s[r - 1];
            pair(a, b, (2 * I(width) - x[a] - x[b]) / 2);
            r -= 2;
        }
        if (l + 1 < r) {
            int a = s[l], b = s[l + 1];
            pair(a, b, (2 * I(width) + x[a] - x[b]) / 2);
        }
    }
    return ans;
}
} // namespace eez::daily
