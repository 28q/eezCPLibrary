#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBlockDifferenceErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBlockDifferenceErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ThreeBlockErasurePlan {
    std::int64_t difference;
    std::vector<std::size_t> kept;
};
// Delete n of 3n ordered entries. Minimize first retained n sum minus last retained n sum.
inline std::optional<ThreeBlockErasurePlan> three_block_difference_erasure(std::span<const int> p) {
    if (p.size() % 3)
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("three block length");
    const int n = int(p.size() / 3);
    if (!n)
        return ThreeBlockErasurePlan{0, {}};
    using Item = std::pair<int, int>;
    std::priority_queue<Item> left;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> right;
    std::vector<std::int64_t> small(n + 1), large(n + 1);
    std::int64_t a = 0, b = 0;
    for (int i = 0; i < 2 * n; ++i) {
        left.emplace(p[i], i);
        a += p[i];
        if (int(left.size()) > n) {
            a -= left.top().first;
            left.pop();
        }
        if (i + 1 >= n)
            small[i + 1 - n] = a;
    }
    for (int i = 3 * n - 1; i >= n; --i) {
        right.emplace(p[i], i);
        b += p[i];
        if (int(right.size()) > n) {
            b -= right.top().first;
            right.pop();
        }
        if (i <= 2 * n)
            large[i - n] = b;
    }
    int cut = n;
    std::int64_t opt = small[0] - large[0];
    for (int j = 1; j <= n; ++j)
        if (small[j] - large[j] < opt) {
            cut = n + j;
            opt = small[j] - large[j];
        }
    std::vector<int> u, v;
    for (int i = 0; i < cut; ++i)
        u.push_back(i);
    for (int i = cut; i < 3 * n; ++i)
        v.push_back(i);
    std::sort(u.begin(), u.end(), [&](int x, int y) { return Item{p[x], x} < Item{p[y], y}; });
    std::sort(v.begin(), v.end(), [&](int x, int y) { return Item{p[x], x} > Item{p[y], y}; });
    u.resize(n);
    v.resize(n);
    u.insert(u.end(), v.begin(), v.end());
    std::sort(u.begin(), u.end());
    return ThreeBlockErasurePlan{opt, {u.begin(), u.end()}};
}
} // namespace eez::daily
