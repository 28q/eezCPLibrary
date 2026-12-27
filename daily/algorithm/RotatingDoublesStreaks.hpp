#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDoublesStreaks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDoublesStreaks.hpp.html
#include <array>
#include <cstddef>
#include <deque>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RotatingDoublesRecord {
    std::size_t streak;
    std::vector<std::pair<std::size_t, std::size_t>> teams;
};
inline RotatingDoublesRecord rotating_doubles_streaks(std::size_t players, std::span<const unsigned> sides) {
    if (players < 5)
        throw std::invalid_argument("need five players");
    std::deque<std::size_t> q;
    for (std::size_t i = 4; i < players; ++i)
        q.push_back(i);
    std::array<std::size_t, 2> front{0, 1}, back{2, 3};
    using T = std::pair<std::size_t, std::size_t>;
    std::array<T, 2> arr{T{0, 2}, T{1, 3}};
    RotatingDoublesRecord z{0, {}};
    std::size_t len = 0;
    unsigned prev = 2;
    T held{};
    auto flush = [&]() {
        if (!len)
            return;
        if (len > z.streak) {
            z.streak = len;
            z.teams.clear();
        }
        if (len == z.streak)
            z.teams.push_back(held);
    };
    for (auto s : sides) {
        if (s > 1)
            throw std::invalid_argument("side");
        if (s != prev) {
            flush();
            prev = s;
            len = 0;
            held = arr[s];
        }
        ++len;
        std::swap(front[s], back[s]);
        auto t = 1 - s;
        auto fresh = q.front();
        q.pop_front();
        q.push_back(back[t]);
        back[t] = front[t];
        front[t] = fresh;
        arr[t] = {back[t], fresh};
    }
    flush();
    return z;
}
} // namespace eez::daily
