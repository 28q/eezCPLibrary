#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitset.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitset.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicBitset {
    using Word = std::uint64_t;
    using Size = std::size_t;
    std::vector<Word> words_;
    Size n_ = 0;

    static Size blocks(Size n) { return n / 64 + (n % 64 != 0); }
    static Word bit(Size i) { return Word{1} << (i % 64); }
    static Word tail(Size n) { return ~Word{0} >> ((64 - n % 64) % 64); }

    // Unused high bits stay zero, including after shrinking.
    void trim() {
        if (n_ % 64) words_.back() &= tail(n_);
    }
    void check(Size i) const {
        if (i >= n_) throw std::out_of_range("DynamicBitset index");
    }
    void same_size(const DynamicBitset& b) const {
        if (n_ != b.n_) throw std::invalid_argument("DynamicBitset size mismatch");
    }

    // Visit destinations before overwriting their sources, even for in-place OR.
    template<bool Left, bool Merge>
    DynamicBitset& shift(Size k) {
        if (!k) return *this;
        if (k >= n_) {
            if constexpr (!Merge) reset();
            return *this;
        }
        const Size q = k / 64, r = k % 64, m = words_.size();
        auto put = [&](Size i, Word x) {
            if constexpr (Merge) words_[i] |= x;
            else words_[i] = x;
        };
        if constexpr (Left) {
            for (Size i = m; i > q;) {
                --i;
                Word x = words_[i - q] << r;
                if (r && i > q) x |= words_[i - q - 1] >> (64 - r);
                put(i, x);
            }
            if constexpr (!Merge) std::fill_n(words_.begin(), q, Word{0});
            trim();
        } else {
            for (Size i = 0; i < m - q; ++i) {
                Word x = words_[i + q] >> r;
                if (r && i + q + 1 < m) x |= words_[i + q + 1] << (64 - r);
                put(i, x);
            }
            if constexpr (!Merge) std::fill(words_.end() - q, words_.end(), Word{0});
        }
        return *this;
    }

public:
    class reference {
        friend class DynamicBitset;
        Word& word_;
        Word mask_;
        reference(Word& word, Word mask) : word_(word), mask_(mask) {}
    public:
        reference(const reference&) = default;
        operator bool() const { return (word_ & mask_) != 0; }
        reference& operator=(bool value) {
            if (value) word_ |= mask_;
            else word_ &= ~mask_;
            return *this;
        }
        reference& operator=(const reference& b) { return *this = bool(b); }
        reference& flip() { word_ ^= mask_; return *this; }
        bool operator~() const { return !bool(*this); }
    };

    DynamicBitset() = default;
    DynamicBitset(const DynamicBitset&) = default;
    DynamicBitset& operator=(const DynamicBitset&) = default;
    DynamicBitset(DynamicBitset&& b) noexcept : n_(std::exchange(b.n_, 0)) {
        words_.swap(b.words_);
    }
    DynamicBitset& operator=(DynamicBitset&& b) noexcept {
        words_.swap(b.words_);
        std::swap(n_, b.n_);
        return *this;
    }
    explicit DynamicBitset(Size n, bool value = false)
        : words_(blocks(n), value ? ~Word{0} : 0), n_(n) { trim(); }
    explicit DynamicBitset(std::string_view s) : DynamicBitset(s.size()) {
        for (Size i = 0; i < n_; ++i) {
            const char c = s[n_ - 1 - i];
            if (c == '1') words_[i / 64] |= bit(i);
            else if (c != '0') throw std::invalid_argument("DynamicBitset non-bit");
        }
    }

    Size size() const { return n_; }
    bool empty() const { return n_ == 0; }
    void resize(Size n, bool value = false) {
        words_.resize(blocks(n), value ? ~Word{0} : 0);
        if (value && n > n_ && n_ % 64) words_[n_ / 64] |= ~tail(n_);
        n_ = n;
        trim();
    }

    bool test(Size i) const { check(i); return (words_[i / 64] & bit(i)) != 0; }
    bool operator[](Size i) const { return test(i); }
    reference operator[](Size i) { check(i); return {words_[i / 64], bit(i)}; }
    DynamicBitset& set(Size i, bool value = true) { (*this)[i] = value; return *this; }
    DynamicBitset& reset(Size i) { return set(i, false); }
    DynamicBitset& flip(Size i) { (*this)[i].flip(); return *this; }
    DynamicBitset& set() {
        std::fill(words_.begin(), words_.end(), ~Word{0});
        trim();
        return *this;
    }
    DynamicBitset& reset() {
        std::fill(words_.begin(), words_.end(), Word{0});
        return *this;
    }
    DynamicBitset& flip() {
        for (auto& w : words_) w = ~w;
        trim();
        return *this;
    }

    bool any() const {
        for (Word w : words_) if (w) return true;
        return false;
    }
    bool none() const { return !any(); }
    bool all() const {
        if (empty()) return true;
        for (Size i = 0; i + 1 < words_.size(); ++i)
            if (words_[i] != ~Word{0}) return false;
        return words_.back() == tail(n_);
    }
    Size count() const {
        Size total = 0;
        for (Word w : words_) total += std::popcount(w);
        return total;
    }
    Size count(Size l, Size r) const {
        if (l > r || r > n_) throw std::out_of_range("DynamicBitset range");
        if (l == r) return 0;
        const Size a = l / 64, b = (r - 1) / 64;
        const Word first = words_[a] & (~Word{0} << (l % 64));
        if (a == b) return std::popcount(first & tail(r));
        Size total = std::popcount(first) + std::popcount(words_[b] & tail(r));
        for (Size i = a + 1; i < b; ++i) total += std::popcount(words_[i]);
        return total;
    }
    Size count_and(const DynamicBitset& b) const {
        same_size(b);
        Size total = 0;
        for (Size i = 0; i < words_.size(); ++i)
            total += std::popcount(words_[i] & b.words_[i]);
        return total;
    }

    // All searches return size() on failure. next/prev are strict.
    Size find_first() const {
        for (Size i = 0; i < words_.size(); ++i)
            if (words_[i]) return 64 * i + std::countr_zero(words_[i]);
        return n_;
    }
    Size find_next(Size i) const {
        if (i >= n_ || ++i == n_) return n_;
        Size j = i / 64;
        Word w = words_[j] & (~Word{0} << (i % 64));
        while (!w && ++j < words_.size()) w = words_[j];
        return w ? 64 * j + std::countr_zero(w) : n_;
    }
    Size find_prev(Size i) const {
        i = std::min(i, n_);
        if (!i) return n_;
        Size j = (i - 1) / 64;
        Word w = words_[j] & tail(i);
        while (!w && j) w = words_[--j];
        return w ? 64 * j + 63 - std::countl_zero(w) : n_;
    }
    Size find_last() const { return find_prev(n_); }

    bool operator==(const DynamicBitset&) const = default;
    DynamicBitset& operator&=(const DynamicBitset& b) {
        same_size(b);
        for (Size i = 0; i < words_.size(); ++i) words_[i] &= b.words_[i];
        return *this;
    }
    DynamicBitset& operator|=(const DynamicBitset& b) {
        same_size(b);
        for (Size i = 0; i < words_.size(); ++i) words_[i] |= b.words_[i];
        return *this;
    }
    DynamicBitset& operator^=(const DynamicBitset& b) {
        same_size(b);
        for (Size i = 0; i < words_.size(); ++i) words_[i] ^= b.words_[i];
        return *this;
    }
    DynamicBitset& operator<<=(Size k) { return shift<true, false>(k); }
    DynamicBitset& operator>>=(Size k) { return shift<false, false>(k); }
    DynamicBitset& or_shift_left(Size k) { return shift<true, true>(k); }
    DynamicBitset& or_shift_right(Size k) { return shift<false, true>(k); }

    friend DynamicBitset operator~(DynamicBitset a) { a.flip(); return a; }
    friend DynamicBitset operator&(DynamicBitset a, const DynamicBitset& b) { a &= b; return a; }
    friend DynamicBitset operator|(DynamicBitset a, const DynamicBitset& b) { a |= b; return a; }
    friend DynamicBitset operator^(DynamicBitset a, const DynamicBitset& b) { a ^= b; return a; }
    friend DynamicBitset operator<<(DynamicBitset a, Size k) { a <<= k; return a; }
    friend DynamicBitset operator>>(DynamicBitset a, Size k) { a >>= k; return a; }

    std::string to_string() const {
        std::string s(n_, '0');
        for (Size i = find_first(); i < n_; i = find_next(i)) s[n_ - 1 - i] = '1';
        return s;
    }
};

}  // namespace eez::daily
