#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LakeDrainCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LakeDrainCompletion.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <set>
namespace eez::daily {
// A rain day fills its lake (spilling forbidden); a dry day may empty one currently full lake.
inline std::optional<std::vector<int>> lake_drain_completion(std::span<const int> initially_full,
                                                             std::span<const int> finally_full,
                                                             std::span<const int> rain) {
    using namespace transport_detail;
    check(initially_full.size() == finally_full.size());
    bits(initially_full);
    bits(finally_full);
    int n = size(initially_full.size()), d = size(rain.size());
    std::vector<int> last(n, -2), assignment(d, -1);
    std::set<int> free;
    for (int i = 0; i < n; ++i)
        if (initially_full[i])
            last[i] = -1;
    auto drain = [&](int lake) {
        auto it = free.upper_bound(last[lake]);
        if (it == free.end())
            return false;
        assignment[*it] = lake;
        free.erase(it);
        last[lake] = -2;
        return true;
    };
    for (int k = 0; k < d; ++k) {
        int v = rain[k];
        if (v == -1) {
            free.insert(k);
            continue;
        }
        check(v >= 0 && v < n);
        if (last[v] != -2 && !drain(v))
            return std::nullopt;
        last[v] = k;
    }
    std::vector<std::pair<int, int>> tail;
    for (int v = 0; v < n; ++v) {
        if (finally_full[v] && last[v] == -2)
            return std::nullopt;
        if (!finally_full[v] && last[v] != -2)
            tail.emplace_back(last[v], v);
    }
    std::sort(tail.rbegin(), tail.rend());
    for (auto [t, v] : tail) {
        (void)t;
        if (!drain(v))
            return std::nullopt;
    }
    return assignment;
}
} // namespace eez::daily
