#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeBankCrossing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SafeBankCrossing.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Ferry two species: a bank is safe if A is absent or A>=B. Both banks must remain safe.
inline std::optional<std::vector<std::pair<int, int>>>
safe_bank_crossing(int a, int b, int capacity, std::size_t max_states = 200000) {
    using namespace transport_detail;
    check(a >= 0 && b >= 0 && capacity >= 0);
    using V = std::vector<std::pair<int, int>>;
    if (a && a < b)
        return std::nullopt;
    if (!a && !b)
        return V{};
    if (!capacity)
        return std::nullopt;
    if (std::int64_t(a) + b <= capacity)
        return V{{a, b}};
    const auto width = std::size_t(b) + 1, height = std::size_t(a) + 1;
    if (height > max_states / 2 / width ||
        height > std::size_t(std::numeric_limits<int>::max()) / 2 / width)
        throw std::length_error("bank states");
    const auto states = 2 * height * width;
    auto safe = [](int x, int y) { return x == 0 || x >= y; };
    auto id = [&](int x, int y, int side) { return int(2 * (std::size_t(x) * width + y) + side); };
    int s = id(a, b, 0), goal = id(0, 0, 1);
    std::vector<int> queue{s}, par(states, -1);
    par[s] = s;
    while (!queue.empty() && par[goal] < 0) {
        std::vector<int> next;
        for (int z : queue) {
            int side = z % 2, x = int(std::size_t(z / 2) / width), y = int(std::size_t(z / 2) % width);
            for (int i = 0; i <= std::min(capacity, side ? a - x : x); ++i)
                for (int j = int(i == 0); j <= std::min(capacity - i, side ? b - y : y); ++j) {
                    int nx = side ? x + i : x - i, ny = side ? y + j : y - j, nz = id(nx, ny, 1 - side);
                    if (par[nz] >= 0 || !safe(nx, ny) || !safe(a - nx, b - ny))
                        continue;
                    par[nz] = z;
                    next.push_back(nz);
                }
        }
        queue.swap(next);
    }
    if (par[goal] < 0)
        return std::nullopt;
    V ans;
    for (int z = goal; z != s; z = par[z]) {
        std::size_t u = std::size_t(z / 2), v = std::size_t(par[z] / 2);
        auto diff = [](int x, int y) { return std::max(x - y, y - x); };
        ans.emplace_back(diff(int(u / width), int(v / width)), diff(int(u % width), int(v % width)));
    }
    std::reverse(ans.begin(), ans.end());
    return ans;
}
} // namespace eez::daily
