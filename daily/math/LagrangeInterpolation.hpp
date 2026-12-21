#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LagrangeInterpolation.hpp
// https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html

#include "BatchInverse.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class LagrangeInterpolation {
    std::vector<T> x_, weighted_;
public:
    LagrangeInterpolation(std::vector<T> x, std::vector<T> y)
        : x_(std::move(x)), weighted_(std::move(y)) {
        const auto n = x_.size();
        if (weighted_.size() != n) throw std::invalid_argument("sample size mismatch");
        std::vector<T> denom(n, T{1});
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < i; ++j) {
                const T d = x_[i] - x_[j];
                if (d == T{}) throw std::invalid_argument("duplicate interpolation nodes");
                denom[i] = denom[i] * d;
                denom[j] = denom[j] * (T{} - d);
            }
        }
        const auto inv = batch_inverse(denom);
        for (std::size_t i = 0; i < n; ++i) weighted_[i] = weighted_[i] * inv[i];
    }

    T eval(T x) const {
        const auto n = x_.size();
        std::vector<T> prefix(n, T{1});
        for (std::size_t i = 1; i < n; ++i) prefix[i] = prefix[i - 1] * (x - x_[i - 1]);
        T y{}, suffix{1};
        for (std::size_t i = n; i > 0; --i) {
            const auto j = i - 1;
            y = y + weighted_[j] * prefix[j] * suffix;
            suffix = suffix * (x - x_[j]);
        }
        return y;
    }
};

// Samples at 0, 1, ..., n-1 in an exact field.
template<class Seq>
auto lagrange_consecutive(const Seq& y, typename Seq::value_type x) {
    using T = typename Seq::value_type;
    const std::size_t n = y.size();
    if (!n) return T{};
    std::vector<T> prefix(n, T{1}), inv_fact(n, T{1});
    T fact{1};
    for (std::size_t i = 1; i < n; ++i) {
        fact = fact * static_cast<T>(i);
        prefix[i] = prefix[i - 1] * (x - static_cast<T>(i - 1));
    }
    if (fact == T{}) throw std::invalid_argument("consecutive interpolation nodes repeat");
    inv_fact.back() = batch_inverse_detail::inverse_of(fact);
    for (std::size_t i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * static_cast<T>(i);
    T result{}, suffix{1};
    for (std::size_t i = n; i > 0; --i) {
        const auto j = i - 1, k = n - i;
        const T term = y[j] * prefix[j] * suffix * inv_fact[j] * inv_fact[k];
        result = k & 1 ? result - term : result + term;
        suffix = suffix * (x - static_cast<T>(j));
    }
    return result;
}

}  // namespace eez::daily
