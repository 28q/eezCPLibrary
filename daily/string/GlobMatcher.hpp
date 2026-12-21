#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobMatcher.hpp
// https://28q.github.io/eezCPLibrary/daily/string/GlobMatcher.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class GlobMatcher {
    using U = std::uint64_t;
    std::vector<U> star_, any_;
    std::array<std::vector<U>, 256> literal_;
    std::size_t m_;
    void close(std::vector<U>& state) const {
        U carry = 0;
        // No adjacent stars, so one epsilon step suffices.
        for (std::size_t w = 0; w < state.size(); ++w) {
            const U take = state[w] & star_[w];
            state[w] |= (take << 1) | carry;
            carry = take >> 63;
        }
    }
    template<class Visit>
    void scan(std::string_view text, Visit visit) const {
        std::vector<U> state(star_.size()), next(state.size());
        state[0] = 1;
        close(state);
        const auto accept = [&] { return bool((state[m_ / 64] >> (m_ % 64)) & 1); };
        visit(0, accept());
        std::size_t len = 0;
        for (unsigned char c : text) {
            U carry = 0;
            const auto& literal = literal_[c];
            for (std::size_t w = 0; w < state.size(); ++w) {
                const U x = state[w] & (any_[w] | (literal.empty() ? 0 : literal[w]));
                next[w] = (state[w] & star_[w]) | (x << 1) | carry;
                carry = x >> 63;
            }
            close(next);
            state.swap(next);
            visit(++len, accept());
        }
    }
public:
    // ? matches one byte, * any byte sequence, backslash quotes one byte.
    explicit GlobMatcher(std::string_view pattern) {
        enum Kind { literal, one, many };
        std::vector<std::pair<Kind, unsigned char>> tokens;
        for (std::size_t i = 0; i < pattern.size(); ++i) {
            const auto c = static_cast<unsigned char>(pattern[i]);
            if (c == '\\') {
                if (++i == pattern.size()) throw std::invalid_argument("dangling glob escape");
                tokens.emplace_back(literal, static_cast<unsigned char>(pattern[i]));
            } else if (c == '?') tokens.emplace_back(one, c);
            else if (c == '*') {
                if (tokens.empty() || tokens.back().first != many) tokens.emplace_back(many, c);
            } else tokens.emplace_back(literal, c);
        }
        m_ = tokens.size();
        const auto words = m_ / 64 + 1;
        star_.resize(words);
        any_.resize(words);
        for (std::size_t i = 0; i < m_; ++i) {
            const auto [kind, c] = tokens[i];
            auto& mask = kind == many ? star_ : kind == one ? any_ : literal_[c];
            if (mask.empty()) mask.resize(words);
            mask[i / 64] |= U{1} << (i % 64);
        }
    }
    bool matches(std::string_view text) const {
        bool exact = false;
        scan(text, [&](std::size_t, bool matched) { exact = matched; });
        return exact;
    }
    std::vector<std::size_t> prefix_lengths(std::string_view text) const {
        std::vector<std::size_t> result;
        scan(text, [&](std::size_t i, bool matched) { if (matched) result.push_back(i); });
        return result;
    }
};

} // namespace eez::daily
