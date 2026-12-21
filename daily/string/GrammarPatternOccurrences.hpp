#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GrammarPatternOccurrences.hpp
// https://28q.github.io/eezCPLibrary/daily/string/GrammarPatternOccurrences.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class GrammarPatternOccurrences {
public:
    using NodeId = std::size_t;
    struct Count {
        std::uint64_t value = 0;
        bool overflow = false;
        friend bool operator==(Count, Count) = default;
    };
    struct StateResult { std::size_t state; Count matches; };
private:
    struct Edge { std::size_t next; bool emits; };
    using Effect = std::vector<StateResult>;
    std::vector<std::array<Edge, 256>> step_;
    std::vector<Effect> nodes_;
    bool empty_pattern_;
    static Count add(Count a, Count b) {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        if (a.overflow || b.overflow || b.value > max - a.value) return {max, true};
        return {a.value + b.value, false};
    }
    Effect identity() const {
        Effect out(step_.size());
        for (std::size_t i = 0; i < out.size(); ++i) out[i] = {i, {}};
        return out;
    }
    static Effect compose(const Effect& a, const Effect& b) {
        Effect out(a.size());
        for (std::size_t i = 0; i < a.size(); ++i) {
            const auto x = a[i], y = b[x.state];
            out[i] = {y.state, add(x.matches, y.matches)};
        }
        return out;
    }
    NodeId add_node(Effect effect) {
        nodes_.push_back(std::move(effect));
        return nodes_.size() - 1;
    }
public:
    explicit GrammarPatternOccurrences(std::string_view p)
        : step_(std::max<std::size_t>(p.size(), 1)), empty_pattern_(p.empty()) {
        if (p.empty()) {
            step_[0].fill({0, true});
            return;
        }
        const auto pi = prefix_function(p);
        for (std::size_t k = 0; k < p.size(); ++k)
            for (unsigned c = 0; c < 256; ++c) {
                if (static_cast<unsigned char>(p[k]) == c)
                    step_[k][c] = k + 1 == p.size() ? Edge{pi.back(), true} : Edge{k + 1, false};
                else step_[k][c] = k ? step_[pi[k - 1]][c] : Edge{0, false};
            }
    }
    std::size_t states() const { return step_.size(); }
    NodeId literal(std::string_view s) {
        auto out = identity();
        for (auto& x : out) for (unsigned char c : s) {
            const auto edge = step_[x.state][c];
            x.state = edge.next;
            if (edge.emits) x.matches = add(x.matches, {1, false});
        }
        return add_node(std::move(out));
    }
    NodeId concat(NodeId left, NodeId right) {
        return add_node(compose(nodes_.at(left), nodes_.at(right)));
    }
    NodeId repeat(NodeId node, std::uint64_t copies) {
        auto x = nodes_.at(node);
        auto out = identity();
        for (; copies; copies >>= 1) {
            if (copies & 1) out = compose(out, x);
            if (copies > 1) x = compose(x, x);
        }
        return add_node(std::move(out));
    }
    StateResult apply(NodeId node, std::size_t state) const {
        return nodes_.at(node).at(state);
    }
    Count occurrences(NodeId node) const {
        return add(apply(node, 0).matches, {empty_pattern_ ? std::uint64_t{1} : std::uint64_t{0}, false});
    }
};

} // namespace eez::daily
