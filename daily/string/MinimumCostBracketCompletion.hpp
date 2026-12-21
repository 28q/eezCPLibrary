#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumCostBracketCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumCostBracketCompletion.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {

struct BracketChoiceCost {
    std::optional<std::int64_t> open, close;
};
struct MinimumCostBracketCompletion {
    std::int64_t cost;
    std::string word;
};

inline std::optional<MinimumCostBracketCompletion>
minimum_cost_bracket_completion(std::span<const BracketChoiceCost> choices) {
    const auto n = choices.size();
    if (n > 9000000) throw std::length_error("minimum cost bracket completion length limit");
    const auto validate = [](std::optional<std::int64_t> c) {
        constexpr auto limit = 1000000000000LL;
        if (c && (*c < -limit || *c > limit))
            throw std::invalid_argument("minimum cost bracket completion cost outside [-1e12,1e12]");
    };
    for (const auto& [a,b] : choices) { validate(a); validate(b); }
    if (n % 2) return std::nullopt;
    using Flip = std::pair<std::int64_t, std::size_t>;
    std::priority_queue<Flip,std::vector<Flip>,std::greater<>> pending;
    std::string word(n, ')');
    std::int64_t balance = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const auto [a,b] = choices[i];
        if (b) {
            --balance;
            if (a) pending.emplace(*a - *b, i);
        } else if (a) {
            ++balance;
            word[i] = '(';
        } else return std::nullopt;
        if (balance < 0) {
            if (pending.empty()) return std::nullopt;
            word[pending.top().second] = '(';
            pending.pop();
            balance += 2;
        }
    }
    if (balance != 0) return std::nullopt;
    std::int64_t cost = 0;
    for (std::size_t i = 0; i < n; ++i)
        cost += *(word[i] == '(' ? choices[i].open : choices[i].close);
    return MinimumCostBracketCompletion{cost, std::move(word)};
}

} // namespace eez::daily
