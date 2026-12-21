#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/ScaledPivotLU.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/ScaledPivotLU.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class ScaledLUStatus { ready,small_pivot,nonfinite_factor };

class ScaledPivotLU {
    using R=long double;
    using V=std::vector<R>;
    std::vector<V> lu_;
    V scales_;
    std::vector<std::size_t> permutation_;
    int permutation_sign_=1;
    ScaledLUStatus status_=ScaledLUStatus::ready;

    static bool finite(std::span<const R> x) {
        return std::all_of(x.begin(),x.end(),[](R v){return std::isfinite(v);});
    }
    void validate_rhs(std::span<const R> rhs) const {
        if (rhs.size()!=size()||!finite(rhs)) throw std::invalid_argument("invalid scaled LU RHS");
    }

public:
    struct LogDeterminant { int sign; R log_abs; };

    // Factor P*D^(-1)*A = L*U, where D contains original row max norms.
    explicit ScaledPivotLU(std::vector<V> matrix,R pivot_tolerance=64*std::numeric_limits<R>::epsilon()):
        lu_(std::move(matrix)),scales_(size()),permutation_(size()) {
        if (!(pivot_tolerance>=0&&pivot_tolerance<1)) throw std::invalid_argument("invalid scaled LU tolerance");
        std::iota(permutation_.begin(),permutation_.end(),std::size_t{0});
        for (std::size_t i=0;i<size();++i) {
            auto& row=lu_[i];
            if (row.size()!=size()||!finite(row)) throw std::invalid_argument("invalid scaled LU matrix");
            for (const auto x:row) scales_[i]=std::max(scales_[i],std::abs(x));
            if (scales_[i]==0) status_=ScaledLUStatus::small_pivot;
            else for (auto& x:row) x/=scales_[i];
        }
        if (!usable()) return;
        for (std::size_t k=0;k<size();++k) {
            std::size_t p=k;
            for (std::size_t i=k+1;i<size();++i)
                if (std::abs(lu_[i][k])>std::abs(lu_[p][k])) p=i;
            if (std::abs(lu_[p][k])<=pivot_tolerance) {
                status_=ScaledLUStatus::small_pivot;
                return;
            }
            if (p!=k) {
                lu_[p].swap(lu_[k]);
                std::swap(permutation_[p],permutation_[k]);
                permutation_sign_=-permutation_sign_;
            }
            for (std::size_t i=k+1;i<size();++i) {
                const auto q=lu_[i][k]/lu_[k][k];
                lu_[i][k]=q;
                for (std::size_t j=k+1;j<size();++j)
                    lu_[i][j]=std::fma(-q,lu_[k][j],lu_[i][j]);
                if (!finite(lu_[i])) { status_=ScaledLUStatus::nonfinite_factor;return; }
            }
        }
    }

    std::size_t size() const noexcept { return lu_.size(); }
    ScaledLUStatus status() const noexcept { return status_; }
    bool usable() const noexcept { return status_==ScaledLUStatus::ready; }

    std::optional<LogDeterminant> determinant_log() const {
        if (!usable()) return std::nullopt;
        int sign=permutation_sign_;
        R sum=0,carry=0;
        for (std::size_t i=0;i<size();++i) {
            const auto p=lu_[i][i];
            if (p<0) sign=-sign;
            const R add=std::log(scales_[permutation_[i]])+std::log(std::abs(p))-carry;
            const R next=sum+add;
            carry=(next-sum)-add;
            sum=next;
        }
        return LogDeterminant{sign,sum};
    }

    std::optional<V> solve(std::span<const R> rhs) const {
        validate_rhs(rhs);
        if (!usable()) return std::nullopt;
        V x(size());
        for (std::size_t i=0;i<size();++i) {
            const auto original=permutation_[i];
            R y=rhs[original]/scales_[original];
            for (std::size_t j=0;j<i;++j) y=std::fma(-lu_[i][j],x[j],y);
            x[i]=y;
        }
        for (std::size_t i=size();i-->0;) {
            for (std::size_t j=i+1;j<size();++j) x[i]=std::fma(-lu_[i][j],x[j],x[i]);
            x[i]/=lu_[i][i];
        }
        if (!finite(x)) throw std::overflow_error("scaled LU solve overflow");
        return x;
    }

    std::optional<V> solve_transposed(std::span<const R> rhs) const {
        validate_rhs(rhs);
        if (!usable()) return std::nullopt;
        V y(size()),x(size());
        for (std::size_t i=0;i<size();++i) {
            R z=rhs[i];
            for (std::size_t j=0;j<i;++j) z=std::fma(-lu_[j][i],y[j],z);
            y[i]=z/lu_[i][i];
        }
        for (std::size_t i=size();i-->0;) {
            for (std::size_t j=i+1;j<size();++j) y[i]=std::fma(-lu_[j][i],y[j],y[i]);
            const auto original=permutation_[i];
            x[original]=y[i]/scales_[original];
        }
        if (!finite(x)) throw std::overflow_error("scaled LU transpose solve overflow");
        return x;
    }
};

} // namespace eez::daily
