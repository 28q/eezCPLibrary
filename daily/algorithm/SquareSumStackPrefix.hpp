#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumStackPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumStackPrefix.hpp.html
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SquareSumPrefixPlan {
    unsigned count;
    std::vector<std::vector<unsigned>> stacks;
};
inline SquareSumPrefixPlan square_sum_stack_prefix(unsigned pegs) {
    if (pegs > 60)
        throw std::out_of_range("peg limit");
    unsigned q = pegs + 2, bound = q * q / 2 + 1 + pegs;
    std::vector<std::vector<unsigned>> from(bound + 1);
    std::vector<unsigned> match(bound + 1), seen(bound + 1);
    unsigned used = 0, n = 0;
    for (unsigned j = 1; j <= bound; ++j) {
        for (unsigned s = 2; s * s < 2 * j; ++s)
            if (s * s > j)
                from[j].push_back(s * s - j);
        auto augment = [&](auto &&rec, unsigned v) -> bool {
            for (auto u : from[v]) {
                if (seen[u] == j)
                    continue;
                seen[u] = j;
                if (!match[u] || rec(rec, match[u])) {
                    match[u] = v;
                    return true;
                }
            }
            return false;
        };
        if (augment(augment, j))
            ++used;
        if (j - used > pegs)
            break;
        n = j;
    }
    std::vector<bool> has_prev(n + 1);
    for (unsigned i = 1; i <= n; ++i)
        if (match[i])
            has_prev[match[i]] = true;
    SquareSumPrefixPlan z{n, {}};
    for (unsigned i = 1; i <= n; ++i)
        if (!has_prev[i]) {
            z.stacks.emplace_back();
            for (auto x = i; x; x = match[x])
                z.stacks.back().push_back(x);
        }
    return z;
}
} // namespace eez::daily
