#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GappedPattern.hpp
// https://28q.github.io/eezCPLibrary/daily/string/GappedPattern.hpp.html
#include "AhoCorasick.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>
class GappedPattern {
public:
    struct Gap { std::size_t min, max; };
    using Interval = std::pair<std::size_t, std::size_t>;
    struct Result {
        std::vector<std::size_t> ends;
        std::optional<std::vector<Interval>> earliest_ending;
    };
private:
    static std::span<const std::string_view> checked(std::span<const std::string_view> blocks,
                                                      std::span<const Gap> gaps) {
        if (blocks.empty() || gaps.size() != blocks.size() - 1)
            throw std::invalid_argument("gapped pattern length");
        for (auto b : blocks) if (b.empty()) throw std::invalid_argument("empty literal block");
        for (const auto& g : gaps) if (g.min > g.max) throw std::invalid_argument("inverted gap");
        return blocks;
    }
    AhoCorasick<Sigma, Alphabet> aho_;
    std::vector<Gap> gaps_;
    std::size_t k_;
public:
    GappedPattern(std::span<const std::string_view> blocks, std::span<const Gap> gaps, Alphabet alphabet = {})
        : aho_(checked(blocks, gaps), std::move(alphabet)), gaps_(gaps.begin(), gaps.end()), k_(blocks.size()) {}
    Result analyze(std::string_view text) const {
        using I = std::size_t;
        constexpr auto none = std::numeric_limits<I>::max();
        std::vector<std::vector<Interval>> hits(k_);
        aho_.for_each_match(text, [&](I id, I l, I r) { hits[id].emplace_back(l, r); });
        std::vector<std::vector<I>> parents(k_);
        for (I i = 1; i < k_; ++i) {
            const auto [lo, hi] = gaps_[i - 1];
            const auto& prev = hits[i - 1];
            I j = 0;
            auto& reach = parents[i];
            reach.resize(hits[i].size(), none);
            for (I x = 0; x < hits[i].size(); ++x) {
                const auto l = hits[i][x].first;
                if (l < lo) continue;
                const I from = l < hi ? 0 : l - hi, to = l - lo;
                while (j < prev.size() && (prev[j].second < from || (i > 1 && parents[i - 1][j] == none))) ++j;
                if (j < prev.size() && prev[j].second <= to) reach[x] = j;
            }
        }
        Result result;
        for (I x = 0; x < hits.back().size(); ++x) {
            if (k_ > 1 && parents.back()[x] == none) continue;
            result.ends.push_back(hits.back()[x].second);
            if (result.earliest_ending) continue;
            auto& lists = result.earliest_ending.emplace(k_);
            I at = x;
            for (I j = k_; j > 0; --j) {
                lists[j - 1] = hits[j - 1][at];
                if (j > 1) at = parents[j - 1][at];
            }
        }
        return result;
    }
};

struct GappedByteAlphabet {
    unsigned char operator()(char c) const { return static_cast<unsigned char>(c); }
};
using ByteGappedPattern = GappedPattern<256, GappedByteAlphabet>;

} // namespace eez::daily
