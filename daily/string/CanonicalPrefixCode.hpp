#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CanonicalPrefixCode.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CanonicalPrefixCode.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class CanonicalPrefixCode {
public:
    struct Code {
        std::uint64_t value;
        unsigned length;
    };
    struct BitStream {
        std::vector<std::uint8_t> bytes;
        std::size_t bits = 0;
    };
private:
    static constexpr auto none = std::numeric_limits<std::size_t>::max();
    struct Node { std::array<std::size_t, 2> child{none, none}; std::size_t symbol = none; };
    std::vector<Code> codes_;
    std::vector<Node> tree_{1};
public:
    // Zero length excludes the symbol. Remaining code lengths are in [1,63].
    explicit CanonicalPrefixCode(std::span<const unsigned> length) : codes_(length.size()) {
        using U = std::uint64_t;
        std::array<U, 64> counts{}, next{};
        for (unsigned x : length) {
            if (x > 63) throw std::invalid_argument("canonical code length must be at most 63");
            if (x) ++counts[x];
        }
        for (unsigned k = 1; k <= 63; ++k) {
            next[k] = (next[k - 1] + counts[k - 1]) << 1;
            if (counts[k] > (U{1} << k) - next[k])
                throw std::invalid_argument("oversubscribed canonical prefix code");
        }
        for (std::size_t i = 0; i < length.size(); ++i) if (const unsigned k = length[i]) {
            const U x = next[k]++;
            codes_[i] = {x, k};
            std::size_t v = 0;
            for (unsigned d = k; d > 0; --d) {
                const bool b = (x >> (d - 1)) & 1;
                auto j = tree_[v].child[b];
                if (j == none) {
                    j = tree_.size();
                    tree_[v].child[b] = j;
                    tree_.emplace_back();
                }
                v = j;
            }
            tree_[v].symbol = i;
        }
    }
    std::optional<Code> code(std::size_t symbol) const {
        const auto x = codes_.at(symbol);
        if (!x.length) return std::nullopt;
        return x;
    }
    BitStream encode(std::span<const std::size_t> symbols) const {
        BitStream out;
        for (auto i : symbols) {
            const auto c = code(i);
            if (!c) throw std::invalid_argument("symbol has no canonical code");
            if (c->length > none - out.bits) throw std::length_error("bit stream too long");
            out.bits += c->length;
        }
        out.bytes.resize(out.bits / 8 + (out.bits % 8 != 0));
        std::size_t i = 0;
        for (auto symbol : symbols) {
            const auto [c, n] = codes_[symbol];
            for (unsigned k = n; k > 0; --k, ++i)
                if ((c >> (k - 1)) & 1) out.bytes[i / 8] |= static_cast<std::uint8_t>(1u << (7 - i % 8));
        }
        return out;
    }
    std::optional<std::vector<std::size_t>> decode(std::span<const std::uint8_t> bytes,
                                                   std::size_t bits) const {
        if (bits / 8 + (bits % 8 != 0) > bytes.size()) return std::nullopt;
        std::vector<std::size_t> out;
        std::size_t v = 0;
        for (std::size_t i = 0; i < bits; ++i) {
            const bool b = (bytes[i / 8] >> (7 - i % 8)) & 1;
            v = tree_[v].child[b];
            if (v == none) return std::nullopt;
            if (tree_[v].symbol != none) {
                out.push_back(tree_[v].symbol);
                v = 0;
            }
        }
        if (v) return std::nullopt;
        return out;
    }
};

} // namespace eez::daily
