#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySegmentation.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DictionarySegmentation.hpp.html
#include "AhoCorasick.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>
class DictionarySegmentation {
public:
    static constexpr auto unreachable = std::numeric_limits<std::size_t>::max();
    struct Piece { std::size_t word, begin, end; };
    struct Result {
        std::vector<std::size_t> min_words;
        std::vector<std::uint64_t> ways;
        std::vector<Piece> last;
        std::optional<std::vector<Piece>> decomposition(std::size_t prefix) const {
            if (min_words.at(prefix) == unreachable) return std::nullopt;
            std::vector<Piece> out;
            out.reserve(min_words[prefix]);
            while (prefix) {
                out.push_back(last[prefix]);
                prefix = out.back().begin;
            }
            std::reverse(out.begin(), out.end());
            return out;
        }
    };
private:
    static std::span<const std::string_view> checked(std::span<const std::string_view> words) {
        for (auto w : words)
            if (w.empty()) throw std::invalid_argument("dictionary contains an empty word");
        return words;
    }
    AhoCorasick<Sigma, Alphabet> aho_;
    std::vector<bool> keep_;
public:
    explicit DictionarySegmentation(std::span<const std::string_view> words, Alphabet alphabet = {})
        : aho_(checked(words), std::move(alphabet)), keep_(words.size()) {
        std::vector<bool> seen(aho_.states());
        for (std::size_t i = 0; i < words.size(); ++i) {
            const auto state = aho_.terminal_state(i);
            keep_[i] = !seen[state];
            seen[state] = true;
        }
    }
    Result analyze(std::string_view text, std::uint64_t mod = 1000000007) const {
        if (!mod) throw std::invalid_argument("segmentation modulus must be positive");
        if (text.size() == unreachable) throw std::length_error("text too large");
        const auto n = text.size() + 1;
        Result out{std::vector<std::size_t>(n, unreachable), std::vector<std::uint64_t>(n),
                   std::vector<Piece>(n)};
        out.min_words[0] = 0;
        out.ways[0] = 1 % mod;
        aho_.for_each_match(text, [&](std::size_t id, std::size_t l, std::size_t r) {
            if (!keep_[id] || out.min_words[l] == unreachable) return;
            auto& dest = out.ways[r];
            const auto src = out.ways[l];
            dest = src >= mod - dest ? src - (mod - dest) : src + dest;
            if (out.min_words[l] + 1 < out.min_words[r]) {
                out.min_words[r] = out.min_words[l] + 1;
                out.last[r] = {id, l, r};
            }
        });
        return out;
    }
};

struct SegmentationByteAlphabet {
    unsigned char operator()(char c) const { return static_cast<unsigned char>(c); }
};
using ByteDictionarySegmentation = DictionarySegmentation<256, SegmentationByteAlphabet>;

} // namespace eez::daily
