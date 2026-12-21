#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BerlekampMassey.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/BerlekampMassey.hpp.html

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The current coefficients fit precisely the prefix seen so far.
template<class T>
class BerlekampMassey {
    std::vector<T> seen_;
    std::vector<T> relation_{T(1)}, previous_{T(1)};
    T inverse_discrepancy_ = T(1);
    std::size_t ncoeff_ = 0, shift_ = 1;

public:
    std::size_t size() const { return seen_.size(); }
    std::size_t order() const { return ncoeff_; }

    std::size_t push(T value) {
        const auto i = size();
        T discrepancy = value;
        for (std::size_t j = 1; j <= ncoeff_; ++j)
            discrepancy = discrepancy + relation_[j] * seen_[i - j];
        seen_.push_back(std::move(value));
        if (discrepancy == T{}) {
            ++shift_;
            return order();
        }
        if (shift_ > relation_.max_size() - previous_.size())
            throw std::length_error("recurrence relation too large");
        const bool raises_order = ncoeff_ <= i / 2;
        std::vector<T> backup;
        if (raises_order) backup = relation_;
        if (relation_.size() < previous_.size() + shift_)
            relation_.resize(previous_.size() + shift_, T{});
        const T scale = discrepancy * inverse_discrepancy_;
        for (std::size_t j = 0; j < previous_.size(); ++j)
            relation_[j + shift_] = relation_[j + shift_] - previous_[j] * scale;
        if (raises_order) {
            ncoeff_ = i + 1 - ncoeff_;
            previous_ = std::move(backup);
            if constexpr (requires { discrepancy.inv(); })
                inverse_discrepancy_ = discrepancy.inv();
            else inverse_discrepancy_ = T(1) / discrepancy;
            shift_ = 1;
        } else {
            ++shift_;
        }
        return order();
    }

    // Oldest coefficient first: a[i] = sum(c[j] * a[i-order()+j]).
    std::vector<T> coefficients() const {
        std::vector<T> out;
        out.reserve(ncoeff_);
        for (std::size_t j = ncoeff_; j > 0; --j) out.push_back(T{} - relation_[j]);
        return out;
    }
};

}  // namespace eez::daily
