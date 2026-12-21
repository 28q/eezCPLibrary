#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteDifferenceSum.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FiniteDifferenceSum.hpp.html

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class FiniteDifferenceSum {
    std::vector<T> delta_, inverse_;
public:
    explicit FiniteDifferenceSum(std::vector<T> samples) {
        const auto n = samples.size();
        delta_.reserve(n);
        for (std::size_t left = n; left > 0; --left) {
            delta_.push_back(samples[0]);
            for (std::size_t i = 1; i < left; ++i) samples[i - 1] = samples[i] - samples[i - 1];
        }
        if (n >= inverse_.max_size()) throw std::length_error("too many finite differences");
        inverse_.assign(n + 1, T{1});
        for (std::size_t i = 1; i <= n; ++i) inverse_[i] = inverse_[i - 1] * static_cast<T>(i);
        const T fact = inverse_[n];
        if (fact == T{}) throw std::invalid_argument("sample count reaches field characteristic");
        T f;
        if constexpr (requires { fact.inv(); }) f = fact.inv();
        else f = T{1} / fact;
        for (std::size_t i = n; i > 0; --i) {
            inverse_[i] = f * inverse_[i - 1];
            f = f * static_cast<T>(i);
        }
    }

    const std::vector<T>& differences() const { return delta_; }

    T prefix(std::uint64_t n) const {
        T result{}, choose{1};
        for (std::size_t i = 0; i < delta_.size() && i < n; ++i) {
            choose = choose * static_cast<T>(n - i) * inverse_[i + 1];
            result = result + delta_[i] * choose;
        }
        return result;
    }

    T sum(std::uint64_t l, std::uint64_t r) const {
        if (l > r) throw std::invalid_argument("reversed sum range");
        return prefix(r) - prefix(l);
    }
};

}  // namespace eez::daily
