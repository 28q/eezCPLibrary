#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/CompositeBinomial.hpp
// https://28q.github.io/eezCPLibrary/daily/math/CompositeBinomial.hpp.html
// Reusable binomial coefficient plan for an arbitrary positive modulus.

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Factor64.hpp"

namespace eez::daily {

class CompositeBinomial {
public:
    using Word = std::uint64_t;

    explicit CompositeBinomial(Word modulus, std::size_t table_budget = 1'000'000,
                               Word fallback_limit = 100'000)
        : modulus_(modulus), fallback_limit_(fallback_limit) {
        if (modulus == 0) throw std::invalid_argument("zero binomial modulus");
        const auto primes = factorize_64(modulus);
        for (std::size_t i = 0; i < primes.size();) {
            const Word p = primes[i];
            Word q = 1;
            unsigned e = 0;
            do {
                q *= p; // Always divides modulus.
                ++e;
            } while (++i < primes.size() && primes[i] == p);
            const Word other = modulus / q;
            // The CRT multiplier is 1 modulo q and 0 modulo every other part.
            Part part{p, q, other * power(other % q, q - q/p - 1, q), e, {}, {}};
            if (q <= table_budget && q <= part.unit.max_size()) {
                table_budget -= std::size_t(q);
                part.unit.assign(std::size_t(q), 1);
                part.inverse_unit.assign(std::size_t(q), 1);
                for (Word j = 1; j < q; ++j)
                    part.unit[j] = j % p == 0 ? part.unit[j-1] : mul(part.unit[j-1], j, q);
                // All units pair with their inverses, except the self-inverses.
                part.inverse_unit.back() = part.unit.back();
                for (Word j = q - 1; j != 0; --j)
                    part.inverse_unit[j-1] = j % p == 0
                        ? part.inverse_unit[j] : mul(part.inverse_unit[j], j, q);
            }
            parts_.push_back(std::move(part));
        }
    }

    [[nodiscard]] Word modulus() const { return modulus_; }

    [[nodiscard]] Word choose(Word n, Word k) const {
        if (k > n || modulus_ == 1) return 0;
        k = std::min(k, n - k);
        if (k == 0) return 1;
        Word answer = 0;
        for (const auto& c : parts_) {
            // The p-adic exponent is nonnegative, independently of the unit part.
            const Word exponent = valuation(n, c.p)
                - valuation(k, c.p) - valuation(n-k, c.p);
            if (exponent >= c.e) continue;
            Word unit;
            if (!c.unit.empty()) {
                unit = stripped(n, c, c.unit);
                unit = mul(unit, stripped(k, c, c.inverse_unit), c.q);
                unit = mul(unit, stripped(n-k, c, c.inverse_unit), c.q);
            } else {
                if (k > fallback_limit_)
                    throw std::length_error("binomial fallback step limit exceeded");
                Word numerator = 1, denominator = 1;
                for (Word i = 1; i <= k; ++i) {
                    Word a = n-k+i, b = i;
                    while (a % c.p == 0) a /= c.p;
                    while (b % c.p == 0) b /= c.p;
                    numerator = mul(numerator, a, c.q);
                    denominator = mul(denominator, b, c.q);
                }
                unit = mul(numerator, power(denominator, c.q-c.q/c.p-1, c.q), c.q);
            }
            const Word residue = mul(unit, power(c.p, exponent, c.q), c.q);
            answer = Word((Wide(answer) + mul(residue, c.crt, modulus_)) % modulus_);
        }
        return answer;
    }

private:
    using Wide = __uint128_t;
    struct Part {
        Word p, q, crt;
        unsigned e;
        std::vector<Word> unit, inverse_unit;
    };
    Word modulus_, fallback_limit_;
    std::vector<Part> parts_;

    static Word mul(Word a, Word b, Word m) { return Word(Wide(a) * b % m); }

    static Word power(Word a, Word n, Word m) {
        Word result = 1;
        while (n) {
            if (n & 1) result = mul(result, a, m);
            n >>= 1;
            if (n) a = mul(a, a, m);
        }
        return result;
    }

    static Word valuation(Word n, Word p) {
        Word sum = 0;
        while ((n /= p) != 0) sum += n;
        return sum;
    }

    static Word stripped(Word n, const Part& c, const std::vector<Word>& table) {
        Word result = 1;
        while (n) {
            if ((n / c.q) & 1) result = mul(result, c.unit.back(), c.q);
            result = mul(result, table[n % c.q], c.q);
            n /= c.p;
        }
        return result;
    }
};

}  // namespace eez::daily
