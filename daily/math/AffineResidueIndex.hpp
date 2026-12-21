#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AffineResidueIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AffineResidueIndex.hpp.html
// Exact order statistics of a finite affine sequence modulo a 64-bit integer.

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class AffineResidueIndex {
public:
    using Word = std::uint64_t;
    struct Hit { Word value, index; };
    struct Occurrence { Word first, period, count; };

    AffineResidueIndex(Word n, Word m, Word a, Word b)
        : n_(n), m_(m), a_(a), b_(b) {
        if (m == 0) throw std::invalid_argument("AffineResidueIndex: zero modulus");
        a_ %= m;
        b_ %= m;
    }

    [[nodiscard]] Word size() const { return n_; }

    [[nodiscard]] Word count_below(Word t) const {
        if (t == 0 || n_ == 0) return 0;
        if (t >= m_) return n_;
        const Wide at_least = floor_sum(n_, m_, a_, Wide(b_) + m_ - t)
                            - floor_sum(n_, m_, a_, b_);
        return n_ - Word(at_least);
    }

    [[nodiscard]] std::optional<Occurrence> occurrences(Word value) const {
        if (n_ == 0 || value >= m_) return std::nullopt;
        const Word diff = sub_mod(value, b_, m_);
        const Word g = std::gcd(a_, m_);
        if (diff % g != 0) return std::nullopt;
        const Word p = m_ / g;
        const Word first = p == 1 ? 0 : Word(Wide(diff / g) * inverse(a_ / g, p) % p);
        if (first >= n_) return std::nullopt;
        return Occurrence{first, p, 1 + (n_ - 1 - first) / p};
    }

    [[nodiscard]] std::optional<Hit> kth(Word k) const {
        if (k >= n_) return std::nullopt;
        Word lo = 0, hi = m_ - 1;
        while (lo < hi) {
            const Word mid = lo + (hi - lo) / 2;
            if (count_below(mid + 1) > k) hi = mid;
            else lo = mid + 1;
        }
        const auto hit = *occurrences(lo);
        return Hit{lo, hit.first + (k - count_below(lo)) * hit.period};
    }

    [[nodiscard]] std::optional<Word> minimum() const {
        if (n_ == 0) return std::nullopt;
        Word n = n_, m = m_, a = a_, b = b_, best = b_;
        while (a != 0) {
            if (a > m / 2) {
                b = Word((Wide(a) * (n - 1) + b) % m);
                a = m - a;
            }
            best = std::min(best, b);
            if (best == 0) break;
            const Word wraps = Word((Wide(a) * (n - 1) + b) / m);
            if (wraps == 0) break;
            // Just after wrap k, the residue is (b - k*m) modulo a.
            b = sub_mod(b % a, m % a, a);
            const Word next_a = sub_mod(0, m % a, a);
            n = wraps;
            m = a;
            a = next_a;
        }
        return std::min(best, b);
    }

private:
    using Wide = __uint128_t;
    Word n_, m_, a_, b_;

    static Word sub_mod(Word a, Word b, Word m) {
        return a >= b ? a - b : m - (b - a);
    }

    static Word inverse(Word a, Word m) {
        Word r = m, s = a, u = 0, v = 1;
        while (s != 0) {
            const Word q = r / s;
            const Word w = sub_mod(u, Word(Wide(q) * v % m), m);
            r %= s;
            std::swap(r, s);
            u = v;
            v = w;
        }
        return u;
    }

    static Wide floor_sum(Word n, Word m, Word a, Wide b) {
        Wide ans = 0;
        while (true) {
            // n is positive at every iteration (the zero-quotient case returns below).
            ans += Wide(n) * (n - 1) / 2 * (a / m) + Wide(n) * (b / m);
            a %= m;
            b %= m;
            const Wide y = Wide(a) * n + b;
            if (y < m) return ans;
            n = Word(y / m);
            b = y % m;
            std::swap(m, a);
        }
    }
};
}  // namespace eez::daily
