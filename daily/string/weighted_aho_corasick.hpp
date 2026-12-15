#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {
// Fixed dictionary, dynamic pattern weights (initially zero).
class WeightedAhoCorasick {
    using U = std::uint64_t;
    struct Node {
        std::array<int, 26> next{};
        int failure = 0, in = 0, out = 0;
        U own = 0;
    };
    std::vector<Node> trie_{1};
    std::vector<int> terminal_, bfs_;
    std::vector<U> bit_;

    static int letter(char c) {
        if (c < 'a' || c > 'z') throw std::invalid_argument("expected lowercase Latin letter");
        return c - 'a';
    }

    void check_state(int state) const {
        if (state < 0 || static_cast<std::size_t>(state) >= trie_.size())
            throw std::out_of_range("automaton state");
    }

    void update(int pos, U delta) {
        for (auto i = std::size_t(pos) + 1; i < bit_.size(); i += i & (U(0) - i))
            bit_[i] += delta;
    }

    U point(int state) const {
        U result = 0;
        for (auto i = std::size_t(trie_[state].in) + 1; i; i &= i - 1) result += bit_[i];
        return result;
    }

public:
    using Weight = std::int64_t;

    explicit WeightedAhoCorasick(const std::vector<std::string>& patterns) {
        terminal_.reserve(patterns.size());
        for (const auto& p : patterns) {
            if (p.empty()) throw std::invalid_argument("empty pattern");
            int v = 0;
            for (char c : p) {
                const int x = letter(c);
                if (!trie_[v].next[x]) {
                    if (trie_.size() >= std::size_t(std::numeric_limits<int>::max()))
                        throw std::length_error("too many automaton states");
                    const int u = static_cast<int>(trie_.size());
                    trie_.emplace_back();
                    trie_[v].next[x] = u;
                }
                v = trie_[v].next[x];
            }
            terminal_.push_back(v);
        }

        bfs_.reserve(trie_.size());
        bfs_.push_back(0);
        for (int u : trie_[0].next) if (u) bfs_.push_back(u);
        for (std::size_t i = 1; i < bfs_.size(); ++i) {
            const int v = bfs_[i], link = trie_[v].failure;
            for (int x = 0; x < 26; ++x) {
                const int u = trie_[v].next[x], fallback = trie_[link].next[x];
                if (!u) trie_[v].next[x] = fallback;
                else {
                    trie_[u].failure = fallback;
                    bfs_.push_back(u);
                }
            }
        }

        // Euler order of the failure tree, using first-child / next-sibling links.
        const int n = states();
        std::vector<int> head(n, -1), next(n, -1), stack{0};
        for (int v = 1; v < n; ++v) {
            const int p = trie_[v].failure;
            next[v] = head[p];
            head[p] = v;
        }
        int clock = 1;
        while (!stack.empty()) {
            const int v = stack.back();
            const int u = head[v];
            if (u < 0) {
                trie_[v].out = clock;
                stack.pop_back();
            } else {
                head[v] = next[u];
                trie_[u].in = clock++;
                stack.push_back(u);
            }
        }
        bit_.resize(std::size_t(n) + 1);
    }

    int states() const { return static_cast<int>(trie_.size()); }

    int advance(int state, char c) const {
        check_state(state);
        return trie_[state].next[letter(c)];
    }

    // Outputs must be representable by Weight. Internal arithmetic is modulo
    // 2^64, so e.g. adding INT64_MIN and subtracting it from a Fenwick cell is safe.
    void add_weight(std::size_t id, Weight delta) {
        if (id >= terminal_.size()) throw std::out_of_range("pattern ID");
        auto& v = trie_[terminal_[id]];
        const U d = static_cast<U>(delta);
        v.own += d;
        update(v.in, d);
        update(v.out, U(0) - d);
    }

    Weight terminal_weight(int state) const {
        check_state(state);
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
        std::vector<U> total(trie_.size());
        for (std::size_t i = 1; i < bfs_.size(); ++i) {
            const int v = bfs_[i];
            total[v] = trie_[v].own + total[trie_[v].failure];
        }
        return std::vector<Weight>(total.begin(), total.end());
    }
};
} // namespace eez::daily
