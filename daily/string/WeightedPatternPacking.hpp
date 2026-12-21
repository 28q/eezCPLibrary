#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPatternPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WeightedPatternPacking.hpp.html
#include "AhoCorasick.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>
class WeightedPatternPacking {
public:
    struct Match { std::size_t word, begin, end; };
    struct Result { std::uint64_t weight; std::vector<Match> matches; };
private:
    static std::span<const std::string_view> checked(std::span<const std::string_view> words,
                                                      std::span<const std::uint64_t> weights) {
        if (words.size() != weights.size()) throw std::invalid_argument("pattern packing weight count");
        for (auto w : words) if (w.empty()) throw std::invalid_argument("empty packing pattern");
        return words;
    }
    AhoCorasick<Sigma, Alphabet> aho_;
    std::vector<std::uint64_t> weights_;
public:
    WeightedPatternPacking(std::span<const std::string_view> words, std::span<const std::uint64_t> weights,
                           Alphabet alphabet = {})
        : aho_(checked(words, weights), std::move(alphabet)), weights_(weights.begin(), weights.end()) {}

    Result maximize(std::string_view text, std::size_t gap = 0) const {
        using I = std::size_t;
        if (text.size() == std::numeric_limits<I>::max()) throw std::length_error("packing text too large");
        const auto n = text.size();
        std::vector<std::uint64_t> best(n + 1);
        std::vector<Match> take(n + 1);
        I reached = 0;
        const auto advance = [&](I r) {
            while (reached < r) {
                best[reached + 1] = best[reached];
                ++reached;
            }
        };
        aho_.for_each_match(text, [&](I id, I l, I r) {
            advance(r);
            const auto v = best[l < gap ? 0 : l - gap], w = weights_[id];
            if (w > std::numeric_limits<std::uint64_t>::max() - v)
                throw std::overflow_error("packing optimum exceeds uint64_t");
            if (v + w > best[r]) {
                best[r] = v + w;
                take[r] = {id, l, r};
            }
        });
        advance(n);
        Result out{best[n], {}};
        for (I r = n; r;) {
            const auto pick = take[r];
            if (!pick.end) { --r; continue; }
            out.matches.push_back(pick);
            r = pick.begin < gap ? 0 : pick.begin - gap;
        }
        std::reverse(out.matches.begin(), out.matches.end());
        return out;
    }
};

struct PackingByteAlphabet {
    unsigned char operator()(char c) const { return static_cast<unsigned char>(c); }
};
using ByteWeightedPatternPacking = WeightedPatternPacking<256, PackingByteAlphabet>;

} // namespace eez::daily
