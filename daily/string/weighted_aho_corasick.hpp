#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/weighted_aho_corasick.hpp
// https://28q.github.io/eezCPLibrary/daily/string/weighted_aho_corasick.hpp.html
#include "AhoCorasick.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {
// Fixed dictionary, dynamic pattern weights (initially zero).
class WeightedAhoCorasick {
    using U = std::uint64_t;
    AhoCorasick<> machine_;
    std::vector<int> in_, out_;
    std::vector<U> own_, bit_;

    static AhoCorasick<> make_machine(const std::vector<std::string>& patterns) {
        for (const auto& p : patterns) if (p.empty()) throw std::invalid_argument("empty pattern");
        return AhoCorasick<>(patterns);
    }

    void update(int pos, U delta) {
        for (auto i = std::size_t(pos) + 1; i < bit_.size(); i += i & (U(0) - i))
            bit_[i] += delta;
    }

    U point(int state) const {
        U result = 0;
        for (auto i = std::size_t(in_[state]) + 1; i; i &= i - 1) result += bit_[i];
        return result;
    }

public:
    using Weight = std::int64_t;

    explicit WeightedAhoCorasick(const std::vector<std::string>& patterns)
        : machine_(make_machine(patterns)), in_(states()), out_(states()), own_(states()),
          bit_(std::size_t(states()) + 1) {
        // Euler order of the failure tree, using first-child / next-sibling links.
        const int n = states();
        std::vector<int> head(n, -1), next(n, -1), stack{0};
        for (int v = 1; v < n; ++v) {
            const int p = machine_.failure(v);
            next[v] = head[p];
            head[p] = v;
        }
        int clock = 1;
        while (!stack.empty()) {
            const int v = stack.back();
            const int u = head[v];
            if (u < 0) {
                out_[v] = clock;
                stack.pop_back();
            } else {
                head[v] = next[u];
                in_[u] = clock++;
                stack.push_back(u);
            }
        }
    }

    int states() const { return machine_.states(); }
    int advance(int state, char c) const { return machine_.advance(state, c); }

    // Outputs must be representable by Weight. Internal arithmetic is modulo
    // 2^64, so e.g. adding INT64_MIN and subtracting it from a Fenwick cell is safe.
    void add_weight(std::size_t id, Weight delta) {
        const auto v = machine_.terminal_state(id);
        const U d = static_cast<U>(delta);
        own_[v] += d;
        update(in_[v], d);
        update(out_[v], U(0) - d);
    }

    Weight terminal_weight(int state) const {
        if (state < 0 || state >= states()) throw std::out_of_range("automaton state");
        return static_cast<Weight>(point(state));
    }

    Weight score(std::string_view text) const {
        int state = 0;
        U result = 0;
        for (char c : text) {
            state = advance(state, c);
            result += point(state);
        }
        return static_cast<Weight>(result);
    }

    // State IDs agree with advance(). A snapshot is not altered by later updates.
    std::vector<Weight> snapshot_terminal_weights() const {
        std::vector<U> total(states());
        const auto& bfs = machine_.bfs_order();
        for (std::size_t i = 1; i < bfs.size(); ++i) {
            const int v = bfs[i];
            total[v] = own_[v] + total[machine_.failure(v)];
        }
        return std::vector<Weight>(total.begin(), total.end());
    }
};
} // namespace eez::daily
