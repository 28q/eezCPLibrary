#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SumTwoSquares.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SumTwoSquares.hpp.html
#include "Factor64.hpp"
#include "ModularSquareRoots.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class TwoSquareOrder { canonical, ordered };

class SumTwoSquares {
    using U = std::uint64_t;
    using W = __int128_t;
    using UW = __uint128_t;
    using Gaussian = std::pair<W, W>;
    U n_, choices_ = 1;
    Gaussian fixed_{1, 0};
    std::vector<std::pair<U, unsigned>> split_;

    static U isqrt(U n) {
        U l = 0, r = U(1) << 32;
        while (r - l > 1) {
            const U m = l + (r - l) / 2;
            if (UW(m) * m <= n) l = m;
            else r = m;
        }
        return l;
    }

    static bool square(U n) {
        const U x = isqrt(n);
        return x * x == n;
    }

    static Gaussian mul(Gaussian a, Gaussian b) {
        return {a.first * b.first - a.second * b.second,
                a.first * b.second + a.second * b.first};
    }

    static Gaussian prime_pair(U p) {
        const auto root = modular_sqrt_prime(p - 1, p);
        if (!root) throw std::logic_error("missing square root of -1 for a split prime");
        U a = p, b = std::min(*root, p - *root);
        while (UW(b) * b > p) {
            const U r = a % b;
            a = b;
            b = r;
        }
        const U rest = p - b * b, c = isqrt(rest);
        if (c * c != rest) throw std::logic_error("Cornacchia did not find a split prime pair");
        return {b, c};
    }

public:
    explicit SumTwoSquares(U n) : n_(n) {
        if (!n) return;
        const auto factors = factorize_64(n);
        for (std::size_t i = 0, j; i < factors.size(); i = j) {
            const U p = factors[i];
            j = i + 1;
            while (j < factors.size() && factors[j] == p) ++j;
            const auto e = static_cast<unsigned>(j - i);
            if (p == 2) {
                for (unsigned t = 0; t < e; ++t) fixed_ = mul(fixed_, {1, 1});
            } else if (p % 4 == 3) {
                if (e % 2) { choices_ = 0; return; }
                for (unsigned t = 0; t < e / 2; ++t) fixed_ = mul(fixed_, {p, 0});
            } else {
                split_.emplace_back(p, e);
                choices_ *= (e + 1);
            }
        }
    }

    U count(TwoSquareOrder order = TwoSquareOrder::canonical) const {
        if (!n_) return 1;
        if (!choices_) return 0;
        const U axis = square(n_);
        if (order == TwoSquareOrder::ordered) return choices_ + axis;
        const U diagonal = n_ % 2 == 0 && square(n_ / 2);
        return static_cast<U>((UW(choices_) + axis + diagonal) / 2);
    }

    std::vector<std::pair<U, U>> enumerate(TwoSquareOrder order = TwoSquareOrder::canonical) const {
        if (!n_) return {{0, 0}};
        if (!choices_) return {};
        std::vector<Gaussian> partial{fixed_};
        for (const auto& [p, e] : split_) {
            const auto pi = prime_pair(p);
            std::vector<Gaussian> power{Gaussian{1, 0}};
            for (unsigned j = 0; j < e; ++j) power.push_back(mul(power.back(), pi));
            std::vector<Gaussian> factor;
            for (unsigned j = 0; j <= e; ++j) {
                const auto q = power[e - j];
                factor.push_back(mul(power[j], {q.first, -q.second}));
            }
            std::vector<Gaussian> next;
            if (partial.size() > next.max_size() / (e + 1))
                throw std::length_error("too many two-square representations");
            next.reserve(partial.size() * (e + 1));
            for (const auto& a : partial)
                for (const auto& b : factor) next.push_back(mul(a, b));
            partial = std::move(next);
        }
        const auto abs = [](W a) { return static_cast<U>(a < 0 ? -a : a); };
        std::vector<std::pair<U, U>> result;
        result.reserve(partial.size());
        for (const auto& a : partial) {
            U x = abs(a.first), y = abs(a.second);
            if (x > y) std::swap(x, y);
            result.emplace_back(x, y);
            if (order == TwoSquareOrder::ordered && x != y) result.emplace_back(y, x);
        }
        std::sort(result.begin(), result.end());
        result.erase(std::unique(result.begin(), result.end()), result.end());
        return result;
    }
};

} // namespace eez::daily
