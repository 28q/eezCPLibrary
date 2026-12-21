#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/rollback_affine_system.hpp
// https://28q.github.io/eezCPLibrary/daily/math/rollback_affine_system.hpp.html
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Exact field: F(0), F(1), ==, -=, *=, *, -, inv() (on nonzero elements).
template<class F>
class RollbackAffineSystem {
    using Size = std::size_t;
    // A nonempty row i has implicit unit coefficient for variable i,
    // with coefficients for variables 0..i-1 followed by the RHS.
    std::vector<std::vector<F>> pivot_;
    std::vector<int> history_;
    Size conflicts_ = 0;
    int rank_ = 0;
    static constexpr int dependent = -1, conflict = -2;

    void check(Size size) const {
        if (size != pivot_.size()) throw std::invalid_argument("wrong number of coefficients");
    }

    void eliminate(std::vector<F>& a, F& rhs, int i) const {
        const auto& p = pivot_[i];
        for (int j = 0; j < i; ++j) a[j] -= a[i] * p[j];
        rhs -= a[i] * p.back();
    }

public:
    explicit RollbackAffineSystem(int variables) {
        if (variables < 0) throw std::invalid_argument("negative number of variables");
        pivot_.resize(variables);
    }

    // Add the equality a*x = rhs. O(d^2) field operations for d variables.
    void add(std::vector<F> a, F rhs) {
        check(a.size());
        for (int i = static_cast<int>(a.size()); i-- > 0;) {
            if (a[i] == F(0)) continue;
            if (!pivot_[i].empty()) {
                eliminate(a, rhs, i);
                continue;
            }
            const F inv = a[i].inv();
            for (int j = 0; j < i; ++j) a[j] *= inv;
            rhs *= inv;
            // Store the i coefficients below the implicit unit pivot, plus the right-hand side.
            std::vector<F> row(a.begin(), a.begin() + i);
            row.push_back(std::move(rhs));
            history_.push_back(i);
            pivot_[i] = std::move(row);
            ++rank_;
            return;
        }
        bool bad = !(rhs == F(0));
        history_.push_back(bad ? conflict : dependent);
        conflicts_ += bad;
    }

    // Use a checkpoint on the current history, not from a discarded branch.
    Size snapshot() const { return history_.size(); }

    void rollback(Size checkpoint) {
        if (checkpoint > snapshot()) throw std::invalid_argument("invalid checkpoint");
        while (snapshot() > checkpoint) {
            const int i = history_.back();
            history_.pop_back();
            if (i == conflict) --conflicts_;
            if (i >= 0) {
                pivot_[i] = {};
                --rank_;
            }
        }
    }

    int rank() const { return rank_; } // coefficient rank, even when inconsistent
    bool consistent() const { return !conflicts_; }

    // On a consistent system, return the common value of form*x, or nullopt
    // if the form is not constant on the solution space.
    // An inconsistent system throws std::logic_error.
    std::optional<F> forced(std::vector<F> form) const {
        check(form.size());
        if (!consistent()) throw std::logic_error("inconsistent system");
        F rhs(0);
        for (int i = static_cast<int>(form.size()); i-- > 0;) if (!(form[i] == F(0))) {
            if (pivot_[i].empty()) return std::nullopt;
            eliminate(form, rhs, i);
        }
        return F(0) - rhs;
    }

    // Return one solution (free variables set to zero), or nullopt if inconsistent.
    std::optional<std::vector<F>> solution() const {
        if (!consistent()) return std::nullopt;
        std::vector<F> x(pivot_.size(), F(0));
        for (Size i = 0; i < x.size(); ++i) if (!pivot_[i].empty()) {
            x[i] = pivot_[i].back();
            for (Size j = 0; j < i; ++j) x[i] -= pivot_[i][j] * x[j];
        }
        return x;
    }
};
} // namespace eez::daily
