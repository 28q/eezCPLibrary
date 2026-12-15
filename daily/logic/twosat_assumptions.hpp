#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// A fixed 2-CNF queried with independent lists of literals required to be true.
// Literal 2*v means !x[v], 2*v+1 means x[v]. Negation toggles the low bit.
class TwoSatAssumptions {
    std::vector<int> component_;
    std::vector<std::vector<int>> dag_;
    bool consistent_ = true;

    void check(int lit) const {
        if (lit < 0 || static_cast<std::size_t>(lit) >= component_.size())
            throw std::out_of_range("literal index");
    }

public:
    static int literal(int variable, bool positive) {
        if (variable < 0 || variable > std::numeric_limits<int>::max() / 2)
            throw std::out_of_range("variable index");
        return 2 * variable + positive;
    }

    // Each clause is (a OR b), with a unit clause represented by (a, a).
    TwoSatAssumptions(int variables, const std::vector<std::pair<int, int>>& clauses) {
        if (variables < 0 || variables > std::numeric_limits<int>::max() / 2)
            throw std::invalid_argument("invalid variable count");
        const int n = 2 * variables;
        component_.assign(n, -1);
        std::vector<std::vector<int>> g(n), reverse(n);
        auto edge = [&](int x, int y) {
            g[x].push_back(y);
            reverse[y].push_back(x);
        };
        for (auto [a, b] : clauses) {
            check(a);
            check(b);
            edge(a ^ 1, b);
            edge(b ^ 1, a);
        }

        // Iterative Kosaraju; SCC IDs increase along edges of the condensation.
        std::vector<int> order;
        order.reserve(n);
        std::vector<unsigned char> seen(n);
        std::vector<std::pair<int, std::size_t>> dfs;
        for (int i = 0; i < n; ++i) if (!seen[i]) {
            seen[i] = 1;
            dfs.emplace_back(i, 0);
            while (!dfs.empty()) {
                auto& [v, next] = dfs.back();
                if (next == g[v].size()) {
                    order.push_back(v);
                    dfs.pop_back();
                } else {
                    const int u = g[v][next++];
                    if (!seen[u]) {
                        seen[u] = 1;
                        dfs.emplace_back(u, 0);
                    }
                }
            }
        }

        int c = 0;
        std::vector<int> stack;
        for (auto it = order.rbegin(); it != order.rend(); ++it) if (component_[*it] < 0) {
            component_[*it] = c;
            stack.push_back(*it);
            while (!stack.empty()) {
                const int v = stack.back();
                stack.pop_back();
                for (int u : reverse[v]) if (component_[u] < 0) {
                    component_[u] = c;
                    stack.push_back(u);
                }
            }
            ++c;
        }

        for (int i = 0; i < n; i += 2) if (component_[i] == component_[i+1]) {
            consistent_ = false;
            return;
        }
        dag_.resize(c);
        for (int v = 0; v < n; ++v) for (int u : g[v])
            if (component_[v] != component_[u])
                dag_[component_[v]].push_back(component_[u]);
    }

    bool consistent() const { return consistent_; }

    std::vector<bool> satisfiable(const std::vector<std::vector<int>>& assumptions) const {
        for (const auto& q : assumptions) for (int lit : q) check(lit);
        std::vector<bool> answer(assumptions.size(), false);
        if (!consistent_ || assumptions.empty()) return answer;

        std::vector<std::uint64_t> mask(dag_.size());
        for (std::size_t begin = 0; begin < assumptions.size();) {
            const std::size_t count = std::min<std::size_t>(64, assumptions.size() - begin);
            std::fill(mask.begin(), mask.end(), 0);
            for (std::size_t b = 0; b < count; ++b)
                for (int lit : assumptions[begin+b]) mask[component_[lit]] |= std::uint64_t(1) << b;

            for (std::size_t c = 0; c < dag_.size(); ++c) if (mask[c])
                for (int d : dag_[c]) mask[d] |= mask[c];
            std::uint64_t bad = 0;
            for (std::size_t i = 0; i < component_.size(); i += 2)
                bad |= mask[component_[i]] & mask[component_[i+1]];
            for (std::size_t b = 0; b < count; ++b) answer[begin+b] = !((bad >> b) & 1);
            begin += count;
        }
        return answer;
    }
};
} // namespace eez::daily
