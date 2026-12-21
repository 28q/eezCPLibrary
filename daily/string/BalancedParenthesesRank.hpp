#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BalancedParenthesesRank.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BalancedParenthesesRank.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class BalancedParenthesesRank {
public:
    struct Count {
        std::uint64_t value = 0;
        bool overflow = false; // True iff the exact count is strictly larger than UINT64_MAX.
        friend bool operator==(Count, Count) = default;
    };
private:
    std::size_t n_;
    std::vector<std::vector<Count>> dp_;
    static Count add(Count a, Count b) {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        if (a.overflow || b.overflow || b.value > max - a.value) return {max, true};
        return {a.value + b.value, false};
    }
    std::optional<std::pair<std::size_t, std::size_t>> parse(std::string_view p) const {
        std::size_t o = 0, c = 0;
        for (char v : p)
            if (v == '(' && o < n_) ++o;
            else if (v == ')' && c < o) ++c;
            else return std::nullopt;
        return std::pair{o, c};
    }
public:
    explicit BalancedParenthesesRank(std::size_t pairs) : n_(pairs) {
        const auto max = std::numeric_limits<std::size_t>::max();
        if (n_ > (max - 1) / 2) throw std::length_error("bracket sequence too large");
        // The table is triangular; this additional size bound avoids overflow even before allocation.
        if (n_ + 1 > max / (n_ + 1)) throw std::length_error("bracket rank table too large");
        dp_.resize(n_ + 1);
        for (std::size_t o = n_ + 1; o-- > 0;) {
            auto& row = dp_[o];
            row.resize(o + 1);
            for (std::size_t c = o + 1; c-- > 0;) {
                if (c == n_) { row[c] = {1, false}; continue; }
                if (o < n_) row[c] = dp_[o + 1][c];
                if (c < o) row[c] = add(row[c], row[c + 1]);
            }
        }
    }
    Count count(std::string_view prefix = {}) const {
        const auto parsed = parse(prefix);
        return parsed ? dp_[parsed->first][parsed->second] : Count{};
    }
    std::optional<Count> rank(std::string_view word) const {
        if (word.size() != 2 * n_) return std::nullopt;
        Count result;
        std::size_t o = 0, c = 0;
        for (char v : word) {
            if (v == '(' && o < n_) ++o;
            else if (v == ')' && c < o) {
                if (o < n_) result = add(result, dp_[o + 1][c]);
                ++c;
            } else return std::nullopt;
        }
        return result;
    }
    std::optional<std::string> kth(std::uint64_t k, std::string_view prefix = {}) const {
        const auto parsed = parse(prefix);
        if (!parsed) return std::nullopt;
        auto [o, c] = *parsed;
        const auto cap = dp_[o][c];
        if (!cap.overflow && k >= cap.value) return std::nullopt;
        std::string out(prefix);
        out.reserve(2 * n_);
        while (c < n_) {
            const auto left = o < n_ ? dp_[o + 1][c] : Count{};
            if (left.overflow || k < left.value) { out.push_back('('); ++o; }
            else { k -= left.value; out.push_back(')'); ++c; }
        }
        return out;
    }
};

} // namespace eez::daily
