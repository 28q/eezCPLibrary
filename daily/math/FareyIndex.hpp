#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FareyIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FareyIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class FareyIndex {
public:
    using U = std::uint64_t;
    using Wide = __uint128_t;
    struct Fraction {
        U numerator, denominator;
        friend bool operator==(Fraction, Fraction) = default;
    };

private:
    using I = __int128_t;
    U n_, size_ = 0;
    std::vector<std::int32_t> mu_;

    // Sum floor((a*i+b)/m) for i in [0,n). Only n is initially bounded by the index.
    static Wide floor_sum(U n, U m, U a, U b) {
        Wide sum = 0;
        for (;;) {
            if (a >= m) { sum += Wide(n) * (n - 1) / 2 * (a / m); a %= m; }
            if (b >= m) { sum += Wide(n) * (b / m); b %= m; }
            const Wide top = Wide(a) * n + b;
            if (top < m) return sum;
            n = static_cast<U>(top / m);
            b = static_cast<U>(top % m);
            std::swap(a, m);
        }
    }

    U rank_sum(U p, U q) const {
        I sum = 1; // 0/1.
        for (U l = 1, r; l <= n_; l = r + 1) {
            const U blocks = n_ / l;
            r = n_ / blocks;
            const I weight = I(mu_[r]) - mu_[l - 1];
            if (weight) sum += weight * I(floor_sum(blocks, q, p, p));
        }
        return static_cast<U>(sum);
    }

public:
    explicit FareyIndex(U n, std::size_t max_denominator = 4'000'000) : n_(n) {
        if (!n) throw std::invalid_argument("Farey denominator bound must be positive");
        if (n > max_denominator || n > static_cast<U>(std::numeric_limits<std::int32_t>::max()) ||
            n >= mu_.max_size())
            throw std::length_error("Farey sieve budget exceeded");
        mu_.resize(n + 1);
        mu_[1] = 1;
        std::vector<bool> composite(n + 1);
        std::vector<std::uint32_t> primes;
        for (U i = 2; i <= n; ++i) {
            if (!composite[i]) { primes.push_back(static_cast<std::uint32_t>(i)); mu_[i] = -1; }
            for (U p : primes) {
                if (p * i > n) break;
                composite[p * i] = true;
                if (i % p == 0) break;
                mu_[p * i] = -mu_[i];
            }
        }
        for (U i = 1; i <= n; ++i) mu_[i] += mu_[i - 1];
        size_ = rank_sum(1, 1);
    }

    U size() const { return size_; }

    U count_leq(U p, U q) const {
        if (!q) throw std::invalid_argument("Farey rank needs a nonzero denominator");
        if (!p) return 1;
        return p >= q ? size_ : rank_sum(p, q);
    }

    Fraction kth(U k) const {
        if (k >= size_) throw std::out_of_range("Farey rank outside sequence");
        Fraction low{0,1}, high{1,1};
        if (!k) return low;
        if (k + 1 == size_) return high;
        for (;;) {
            const auto move = [](Fraction a, Fraction b, U steps) {
                return Fraction{a.numerator + steps * b.numerator, a.denominator + steps * b.denominator};
            };
            const auto rank = [&](Fraction f) { return count_leq(f.numerator, f.denominator) - 1; };
            if (low.denominator + high.denominator > n_)
                throw std::logic_error("no Farey fraction between adjacent bounds");
            const Fraction mid = move(low, high, 1);
            const U at = rank(mid);
            if (at == k) return mid;
            const bool upward = at < k;
            auto& base = upward ? low : high;
            const Fraction other = upward ? high : low;
            const U cap = (n_ - base.denominator) / other.denominator;
            const auto same_side = [&](U r) { return upward ? r < k : r > k; };
            U good = 1, stop = cap + 1;
            while (good < cap) {
                const U j = std::min(cap, 2 * good);
                const Fraction f = move(base, other, j);
                const U r = rank(f);
                if (r == k) return f;
                if (!same_side(r)) { stop = j; break; }
                good = j;
            }
            while (stop - good > 1) {
                const U j = good + (stop - good) / 2;
                const Fraction f = move(base, other, j);
                const U r = rank(f);
                if (r == k) return f;
                if (same_side(r)) good = j;
                else stop = j;
            }
            base = move(base, other, good);
        }
    }

    Wide primitive_rectangle(U width, U height) const {
        const U limit = std::min(width, height);
        if (limit > n_) throw std::out_of_range("primitive rectangle exceeds Farey sieve");
        I sum = 0;
        for (U l = 1, r; l <= limit; l = r + 1) {
            const U w = width / l, h = height / l;
            r = std::min(width / w, height / h);
            sum += (I(mu_[r]) - mu_[l - 1]) * w * h;
        }
        return static_cast<Wide>(sum);
    }
};

} // namespace eez::daily
