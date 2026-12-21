#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AhoCorasick.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct LowercaseAlphabet {
    int operator()(char c) const { return c >= 'a' && c <= 'z' ? c - 'a' : -1; }
};

template<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>
class AhoCorasick {
    static_assert(Sigma > 0);
    using Size = std::size_t;
    static constexpr auto none = std::numeric_limits<Size>::max();
    struct Node {
        std::array<int, Sigma> next{};
        int parent = 0, failure = 0, output = -1;
        Size ids = none;
    };
    Alphabet alphabet_;
    std::vector<Node> nodes_{1};
    std::vector<int> terminals_, bfs_{0};
    std::vector<Size> lengths_, next_id_;

    void check(int v) const {
        if (v < 0 || v >= states()) throw std::out_of_range("automaton state");
    }
    Size letter(char c) const {
        auto x = static_cast<Size>(alphabet_(c));
        if (x >= Sigma) throw std::invalid_argument("character outside alphabet");
        return x;
    }

public:
    template<class Dict>
    explicit AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet)) {
        for (const std::string_view p : patterns) {
            int v = 0;
            for (char c : p) {
                const auto x = letter(c);
                if (!nodes_[v].next[x]) {
                    if (nodes_.size() >= Size(std::numeric_limits<int>::max()))
                        throw std::length_error("too many automaton states");
                    nodes_[v].next[x] = states();
                    nodes_.emplace_back();
                    nodes_.back().parent = v;
                }
                v = nodes_[v].next[x];
            }
            next_id_.push_back(nodes_[v].ids);
            nodes_[v].ids = terminals_.size();
            terminals_.push_back(v);
            lengths_.push_back(p.size());
        }
        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);
        for (Size i = 1; i < bfs_.size(); ++i) {
            const auto v = bfs_[i], f = nodes_[v].failure;
            nodes_[v].output = nodes_[f].ids == none ? nodes_[f].output : f;
            for (Size x = 0; x < Sigma; ++x) {
                const int u = nodes_[v].next[x], w = nodes_[f].next[x];
                if (!u) nodes_[v].next[x] = w;
                else {
                    nodes_[u].failure = w;
                    bfs_.push_back(u);
                }
            }
        }
    }

    int states() const { return static_cast<int>(nodes_.size()); }
    int advance(int v, char c) const { check(v); return nodes_[v].next[letter(c)]; }
    int parent(int v) const { check(v); return nodes_[v].parent; }
    int failure(int v) const { check(v); return nodes_[v].failure; }
    int terminal_state(Size id) const { return terminals_.at(id); }
    const std::vector<int>& bfs_order() const { return bfs_; }

    template<class Visit>
    void for_each_output(int v, Visit&& visit) const {
        check(v);
        for (; v >= 0; v = nodes_[v].output)
            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);
    }

    template<class Visit>
    void for_each_match(std::string_view text, Visit&& visit) const {
        int v = 0;
        Size r = 0;
        auto output = [&](Size id) { visit(id, r - lengths_[id], r); };
        for_each_output(v, output);
        for (char c : text) {
            ++r;
            v = advance(v, c);
            for_each_output(v, output);
        }
    }

    std::vector<Size> occurrence_counts(std::string_view text) const {
        std::vector<Size> sum(nodes_.size());
        int v = 0;
        ++sum[0];
        for (char c : text) {
            v = advance(v, c);
            ++sum[v];
        }
        for (Size i = bfs_.size(); i > 1; --i) {
            const auto u = bfs_[i - 1];
            sum[nodes_[u].failure] += sum[u];
        }
        std::vector<Size> out;
        out.reserve(terminals_.size());
        for (int u : terminals_) out.push_back(sum[u]);
        return out;
    }
};

} // namespace eez::daily
