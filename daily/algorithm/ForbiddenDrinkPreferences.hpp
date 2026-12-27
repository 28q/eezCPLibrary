#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenDrinkPreferences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenDrinkPreferences.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
struct DrinkPreferencePlan {
    std::uint64_t complaints;
    std::string recipe;
};
inline std::optional<DrinkPreferencePlan>
forbidden_drink_preferences(std::size_t p, std::span<const std::string> w, std::span<const std::string> f) {
    using U = std::uint64_t;
    if (p > 1000 || w.size() > 1000000 || (p && f.size() > 2000000 / p))
        throw std::length_error("recipe limits");
    auto check = [&](const auto &s) {
        if (s.size() != p || s.find_first_not_of("01") != std::string::npos)
            throw std::invalid_argument("binary recipe width");
    };
    std::vector<std::array<U, 2>> cost(p);
    for (auto &s : w) {
        check(s);
        for (std::size_t i = 0; i < p; ++i)
            ++cost[i][s[i] == '0' ? 1 : 0];
    }
    std::vector<U> free(p + 1);
    for (std::size_t i = p; i--;)
        free[i] = free[i + 1] + std::min(cost[i][0], cost[i][1]);
    constexpr U inf = std::numeric_limits<U>::max() / 4;
    struct N {
        std::array<int, 2> go{-1, -1};
        std::size_t depth = 0;
        U val = 0;
        bool blocked = false;
        unsigned choice = 0;
    };
    std::vector<N> tr(1);
    for (auto &s : f) {
        check(s);
        int v = 0;
        for (char ch : s) {
            unsigned c = ch - '0';
            if (tr[v].go[c] == -1) {
                auto d = tr[v].depth + 1;
                tr[v].go[c] = static_cast<int>(tr.size());
                tr.emplace_back();
                tr.back().depth = d;
            }
            v = tr[v].go[c];
        }
        tr[v].blocked = true;
    }
    for (std::size_t i = tr.size(); i--;) {
        auto &v = tr[i];
        auto d = v.depth;
        if (d == p) {
            v.val = v.blocked ? inf : 0;
            continue;
        }
        v.val = inf;
        for (unsigned c = 0; c < 2; ++c) {
            int j = v.go[c];
            U z = j < 0 ? free[d + 1] : tr[j].val;
            if (z != inf && cost[d][c] + z < v.val) {
                v.choice = c;
                v.val = z + cost[d][c];
            }
        }
    }
    if (tr[0].val == inf)
        return std::nullopt;
    DrinkPreferencePlan z{tr[0].val, {}};
    int v = 0;
    for (std::size_t i = 0; i < p; ++i) {
        unsigned c = v < 0 ? static_cast<unsigned>(cost[i][1] < cost[i][0]) : tr[v].choice;
        z.recipe.push_back(static_cast<char>('0' + c));
        if (v >= 0)
            v = tr[v].go[c];
    }
    return z;
}
} // namespace eez::daily
