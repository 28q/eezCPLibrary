#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicParentheses.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class DynamicParentheses {
public:
    struct Summary {
        std::size_t unmatched_open, unmatched_close;
        bool balanced() const { return !unmatched_open && !unmatched_close; }
    };
private:
    struct Join {
        Summary operator()(Summary a, Summary b) const {
            const auto k = std::min(a.unmatched_open, b.unmatched_close);
            return {a.unmatched_open - k + b.unmatched_open,
                    a.unmatched_close + b.unmatched_close - k};
        }
    };
    static Summary encode(char c) {
        if (c == '(') return {1, 0};
        if (c == ')') return {0, 1};
        throw std::invalid_argument("expected a parenthesis");
    }
    static std::vector<Summary> encode(std::string_view s) {
        std::vector<Summary> out;
        out.reserve(s.size());
        for (char c : s) out.push_back(encode(c));
        return out;
    }
    SegmentTree<Summary, Join> tree_;
public:
    explicit DynamicParentheses(std::string_view s) : tree_(encode(s), {0, 0}, Join{}) {}
    std::size_t size() const { return tree_.size(); }
    char get(std::size_t i) const { return tree_.get(i).unmatched_open ? '(' : ')'; }
    void set(std::size_t i, char symbol) { tree_.set(i, encode(symbol)); }
    void flip(std::size_t i) { set(i, get(i) == '(' ? ')' : '('); }
    Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l, r); }

    std::optional<std::size_t> first_unmatched_close(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("parentheses interval");
        const auto j = tree_.max_right(l, [](Summary s) { return !s.unmatched_close; });
        if (j < r) return j;
        return std::nullopt;
    }
    std::optional<std::size_t> match(std::size_t i) const {
        if (get(i) == '(') return first_unmatched_close(i + 1, size());
        const auto j = tree_.min_left(i, [](Summary s) { return !s.unmatched_open; });
        if (!j) return std::nullopt;
        return j - 1;
    }
};

} // namespace eez::daily
