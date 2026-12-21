#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicStringHash.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DynamicStringHash.hpp.html
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class DynamicStringHash {
public:
    using Residues = std::array<std::uint64_t, 2>;
    static constexpr Residues moduli{1000000007, 1000000009};
    struct Hash {
        std::size_t length = 0;
        Residues value{};
        friend bool operator==(const Hash&, const Hash&) = default;
    };
    struct Summary { Hash forward, reverse; };
private:
    static constexpr Residues default_base{911382323, 972663749};
    struct Join {
        std::shared_ptr<const std::vector<Residues>> power;
        Hash merge(Hash a, Hash b) const {
            for (unsigned k = 0; k < 2; ++k)
                a.value[k] = (a.value[k] * (*power)[b.length][k] + b.value[k]) % moduli[k];
            a.length += b.length;
            return a;
        }
        Summary operator()(Summary a, Summary b) const {
            return {merge(a.forward, b.forward), merge(b.reverse, a.reverse)};
        }
    };
    static Summary item(unsigned char x) {
        const std::uint64_t c = std::uint64_t(x) + 1;
        const Hash h{1, {c, c}};
        return {h, h};
    }
    static std::vector<Summary> leaves(std::string_view text) {
        std::vector<Summary> a;
        a.reserve(text.size());
        for (unsigned char x : text) a.push_back(item(x));
        return a;
    }
    static Join join(std::size_t n, Residues b) {
        for (unsigned k = 0; k < 2; ++k)
            if (b[k] < 2 || b[k] > moduli[k] - 2) throw std::invalid_argument("rolling hash base out of range");
        if (n == std::numeric_limits<std::size_t>::max()) throw std::length_error("hash length overflow");
        auto p = std::make_shared<std::vector<Residues>>(n + 1);
        (*p)[0] = {1, 1};
        for (std::size_t i = 1; i <= n; ++i)
            for (unsigned k = 0; k < 2; ++k) (*p)[i][k] = (*p)[i - 1][k] * b[k] % moduli[k];
        return {p};
    }
    SegmentTree<Summary, Join> tree_;
    void check(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("string hash range");
    }
public:
    explicit DynamicStringHash(std::string_view s, Residues bases = default_base)
        : tree_(leaves(s), Summary{}, join(s.size(), bases)) {}
    std::size_t size() const { return tree_.size(); }
    unsigned char get(std::size_t pos) const { return static_cast<unsigned char>(tree_.get(pos).forward.value[0] - 1); }
    void set(std::size_t pos, unsigned char value) { tree_.set(pos, item(value)); }
    Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l, r); }
    bool probably_equal(std::size_t l, std::size_t r, std::size_t a, std::size_t b) const {
        return query(l, r).forward == query(a, b).forward;
    }
    bool probably_palindrome(std::size_t l, std::size_t r) const {
        const auto h = query(l, r);
        return h.forward == h.reverse;
    }
    std::size_t probable_lcp(std::size_t l, std::size_t r, std::size_t a, std::size_t b) const {
        check(l, r); check(a, b);
        std::size_t lo = 0, hi = std::min(r - l, b - a);
        while (lo < hi) {
            const auto mid = lo + (hi - lo) / 2 + 1;
            if (probably_equal(l, l + mid, a, a + mid)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }
};

} // namespace eez::daily
