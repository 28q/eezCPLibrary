#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceOccurrenceRank.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceOccurrenceRank.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

class SubsequenceOccurrenceRank {
public:
    struct Count {
        std::uint64_t value = 0;
        bool overflow = false;
        friend bool operator==(Count, Count) = default;
    };
private:
    static Count add(Count a, Count b) {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        if (a.overflow || b.overflow || b.value > max - a.value) return {max, true};
        return {a.value + b.value, false};
    }
    std::string text_, pattern_;
    std::vector<Count> ways_;
    const Count& at(std::size_t i, std::size_t j) const { return ways_[i * (pattern_.size() + 1) + j]; }
public:
    SubsequenceOccurrenceRank(std::string_view text, std::string_view pattern)
        : text_(text), pattern_(pattern) {
        const auto n = text_.size(), m = pattern_.size();
        if (n + 1 > ways_.max_size() / (m + 1))
            throw std::length_error("subsequence rank table too large");
        ways_.resize((n + 1) * (m + 1));
        for (std::size_t i = n + 1; i-- > 0;) {
            ways_[i * (m + 1) + m] = {1, false};
            if (i == n) continue;
            for (std::size_t j = m; j-- > 0;) {
                auto x = at(i + 1, j);
                if (text_[i] == pattern_[j]) x = add(x, at(i + 1, j + 1));
                ways_[i * (m + 1) + j] = x;
            }
        }
    }
    Count count_suffix(std::size_t text_start = 0, std::size_t pattern_start = 0) const {
        if (text_start > text_.size() || pattern_start > pattern_.size())
            throw std::out_of_range("subsequence suffix range");
        return at(text_start, pattern_start);
    }
    std::optional<std::vector<std::size_t>> kth(std::uint64_t rank) const {
        const auto n = text_.size(), m = pattern_.size();
        const auto c = at(0, 0);
        if (!c.overflow && rank >= c.value) return std::nullopt;
        std::vector<std::size_t> result;
        result.reserve(m);
        for (std::size_t i = 0, j = 0; i < n && j < m; ++i) if (text_[i] == pattern_[j]) {
            const auto go = at(i + 1, j + 1);
            if (go.overflow || rank < go.value) { result.push_back(i); ++j; }
            else rank -= go.value;
        }
        return result;
    }
    std::optional<Count> rank(std::span<const std::size_t> positions) const {
        if (positions.size() != pattern_.size()) return std::nullopt;
        Count out;
        for (std::size_t i = 0, j = 0; j < positions.size(); ++j) {
            const auto end = positions[j];
            if (end < i || end >= text_.size() || text_[end] != pattern_[j]) return std::nullopt;
            for (; i < end; ++i) if (text_[i] == pattern_[j]) out = add(out, at(i + 1, j + 1));
            ++i;
        }
        return out;
    }
};

} // namespace eez::daily
