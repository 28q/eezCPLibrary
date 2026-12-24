#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoadCheckpointCollection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoadCheckpointCollection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CollectionRoadRun {
    int road;
    std::size_t left, right;
};
struct CheckpointCollectionPlan {
    std::int64_t gain;
    std::vector<CollectionRoadRun> runs;
};
// Traverse increasing roads from start to end, switching only at shared values.
// Every visited number, including a shared checkpoint, scores once.
inline std::optional<CheckpointCollectionPlan>
two_road_checkpoint_collection(std::span<const int> a, std::span<const int> b) {
    if (a.size() > std::size_t(std::numeric_limits<int>::max()) ||
        b.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("road length");
    for (std::size_t i = 1; i < a.size(); ++i)
        if (a[i] <= a[i - 1])
            return std::nullopt;
    for (std::size_t i = 1; i < b.size(); ++i)
        if (b[i] <= b[i - 1])
            return std::nullopt;
    CheckpointCollectionPlan out{0, {}};
    std::size_t l = 0, r = 0, i = 0, j = 0;
    std::int64_t x = 0, y = 0;
    auto settle = [&]() {
        const bool first = x >= y;
        out.gain += std::max(x, y);
        const auto s = first ? l : r, t = first ? i : j;
        if (s < t)
            out.runs.push_back({first ? 0 : 1, s, t});
        l = i;
        r = j;
        x = y = 0;
    };
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) {
            x += a[i++];
        } else if (b[j] < a[i]) {
            y += b[j++];
        } else {
            x += a[i++];
            y += b[j++];
            settle();
        }
    }
    while (i < a.size())
        x += a[i++];
    while (j < b.size())
        y += b[j++];
    settle();
    return out;
}
} // namespace eez::daily
