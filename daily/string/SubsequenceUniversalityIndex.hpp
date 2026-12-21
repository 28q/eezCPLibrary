#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceUniversalityIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceUniversalityIndex.hpp.html
#include <array>
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class SubsequenceUniversalityIndex {
    std::string text_;
    std::array<bool, 256> alphabet_{};
    std::size_t sigma_ = 0;
    std::vector<std::vector<std::size_t>> jump_;
    void check(std::size_t l, std::size_t r) const {
        if (l > r || r > text_.size()) throw std::out_of_range("subsequence universality interval");
    }
public:
    SubsequenceUniversalityIndex(std::string_view text, std::string_view alphabet) : text_(text) {
        for (unsigned char c : alphabet) if (!alphabet_[c]) { alphabet_[c] = true; ++sigma_; }
        if (!sigma_) throw std::invalid_argument("empty universality alphabet");
        const auto n = text_.size();
        if (n > std::numeric_limits<std::size_t>::max() - 2) throw std::length_error("universality index length");
        const auto none = n + 1;
        std::vector<std::size_t> first(n + 2, none);
        std::array<std::size_t, 256> freq{};
        std::size_t missing = sigma_, r = 0;
        for (std::size_t l = 0; l < n; ++l) {
            while (missing && r < n) {
                const auto c = static_cast<unsigned char>(text_[r++]);
                if (alphabet_[c] && !freq[c]++) --missing;
            }
            if (!missing) first[l] = r;
            const auto c = static_cast<unsigned char>(text_[l]);
            if (alphabet_[c] && !--freq[c]) ++missing;
        }
        jump_.push_back(std::move(first));
        const auto levels = std::bit_width(n / sigma_);
        for (int b = 1; b < levels; ++b) {
            const auto& prev = jump_.back();
            std::vector<std::size_t> next(n + 2);
            for (std::size_t i = 0; i <= none; ++i) next[i] = prev[prev[i]];
            jump_.push_back(std::move(next));
        }
    }
    std::size_t query(std::size_t l, std::size_t r) const {
        check(l, r);
        std::size_t answer = 0;
        for (std::size_t b = jump_.size(); b > 0; --b)
            if (const auto next = jump_[b - 1][l]; next <= r) {
                answer += std::size_t{1} << (b - 1);
                l = next;
            }
        return answer;
    }
    // Return one shortest absent subsequence of the interval; not necessarily lexicographically smallest.
    std::string witness(std::size_t l, std::size_t r) const {
        check(l, r);
        std::string answer;
        while (jump_[0][l] <= r) {
            l = jump_[0][l];
            answer.push_back(text_[l - 1]);
        }
        std::array<bool, 256> present{};
        for (std::size_t i = l; i < r; ++i) present[static_cast<unsigned char>(text_[i])] = true;
        for (unsigned c = 0; c < 256; ++c)
            if (alphabet_[c] && !present[c]) { answer.push_back(static_cast<char>(c)); break; }
        return answer;
    }
};

} // namespace eez::daily
