#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/HypergraphDerivation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/HypergraphDerivation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct DerivationRule {
    int head;
    std::uint64_t cost;
    std::vector<int> premises;
};
enum class DerivationCost { sum, parallel_max };
struct HypergraphDerivation {
    std::vector<std::optional<std::uint64_t>> cost;
    std::vector<std::optional<std::size_t>> chosen_rule;
    std::vector<int> order; // Premises of each chosen rule precede its head.
};

// One rule may require multiple copies of the same premise. In sum mode
// costs are counted per occurrence in a derivation tree, not shared globally.
inline HypergraphDerivation minimum_hypergraph_derivation(
    int n,std::span<const DerivationRule> rules,DerivationCost mode = DerivationCost::sum) {
    using W = std::uint64_t;
    using Id = std::size_t;
    using Item = std::tuple<W,int,Id>;
    if (n < 0) throw std::invalid_argument("negative derivation graph size");
    if (mode != DerivationCost::sum && mode != DerivationCost::parallel_max)
        throw std::invalid_argument("unknown derivation cost mode");
    auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("derivation graph vertex");
    };
    std::vector<std::vector<Id>> uses(n);
    std::vector<std::optional<W>> accum(rules.size(),W{0});
    std::vector<Id> unresolved(rules.size());
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> ready;
    const W max = std::numeric_limits<W>::max();
    auto enqueue = [&](Id r) {
        if (accum[r] && rules[r].cost <= max-*accum[r])
            ready.emplace(rules[r].cost+*accum[r],rules[r].head,r);
    };
    for (Id r = 0; r < rules.size(); ++r) {
        check(rules[r].head);
        unresolved[r] = rules[r].premises.size();
        for (int v : rules[r].premises) { check(v); uses[v].push_back(r); }
        if (!unresolved[r]) enqueue(r);
    }

    HypergraphDerivation result;
    result.cost.resize(n); result.chosen_rule.resize(n);
    while (!ready.empty()) {
        const auto [d,u,choice] = ready.top(); ready.pop();
        if (result.cost[u]) continue;
        result.cost[u] = d;
        result.chosen_rule[u] = choice;
        result.order.push_back(u);
        for (Id r : uses[u]) {
            auto& value = accum[r];
            if (value) {
                if (mode == DerivationCost::parallel_max) *value = std::max(*value,d);
                else if (d > max-*value) value.reset();
                else *value += d;
            }
            if (--unresolved[r] == 0) enqueue(r);
        }
    }
    return result;
}

} // namespace eez::daily
