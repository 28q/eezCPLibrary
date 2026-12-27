#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetDiceGroupRerolls.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetDiceGroupRerolls.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline long double target_dice_group_rerolls(unsigned m, std::vector<unsigned> goal,
                                             std::size_t state_cap = 500000) {
    if (!m || m > 50 || goal.size() > m)
        throw std::invalid_argument("dice faces/parts");
    unsigned total = 0;
    for (auto x : goal) {
        if (!x || x > 50 - total)
            throw std::invalid_argument("positive partition of <=50");
        total += x;
    }
    goal.resize(m);
    std::sort(goal.begin(), goal.end());
    std::map<std::vector<unsigned>, long double> memo;
    auto solve = [&](auto &&self, std::vector<unsigned> const &a) -> long double {
        if (a == goal)
            return 0;
        auto it = memo.find(a);
        if (it != memo.end())
            return it->second;
        if (memo.size() >= state_cap)
            throw std::length_error("dice state cap");
        auto pos = memo.emplace(a, 0.L).first;
        std::vector<std::pair<long double, unsigned>> opt;
        for (unsigned i = 0; i < m;) {
            unsigned j = i + 1;
            while (j < m && a[j] == a[i])
                ++j;
            if (a[j - 1] < goal[j - 1]) {
                auto child = a;
                ++child[j - 1];
                opt.emplace_back(self(self, child), j - i);
            }
            i = j;
        }
        std::sort(opt.begin(), opt.end());
        unsigned faces = 0;
        long double n = m, best = std::numeric_limits<long double>::infinity();
        for (auto [v, c] : opt) {
            faces += c;
            n += v * c;
            best = std::min(best, n / faces);
        }
        pos->second = best;
        return best;
    };
    return solve(solve, std::vector<unsigned>(m));
}
} // namespace eez::daily
