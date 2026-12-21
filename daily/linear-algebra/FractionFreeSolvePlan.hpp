#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/FractionFreeSolvePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FractionFreeSolvePlan.hpp.html
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Int>
class FractionFreeSolvePlan {
    std::vector<std::vector<Int>> a_;
    std::vector<std::size_t> swaps_;
    Int det_=1;

public:
    struct Solution { std::vector<Int> numerators; Int denominator; };

    // Exact integer / with no rounding at each elimination and substitution division.
    explicit FractionFreeSolvePlan(std::vector<std::vector<Int>> a):a_(std::move(a)) {
        const auto n=a_.size();
        for (const auto& row:a_)
            if (row.size()!=n) throw std::invalid_argument("fraction-free matrix shape");
        if (!n) return;
        Int prev=1;
        bool negate=false;
        swaps_.reserve(n-1);
        for (std::size_t k=0;k+1<n;++k) {
            auto p=k;
            while (p<n&&a_[p][k]==0) ++p;
            if (p==n) { det_=0; return; }
            swaps_.push_back(p);
            if (p!=k) {
                // Earlier entries store multipliers in the original chronological row order.
                for (std::size_t j=k;j<n;++j) std::swap(a_[k][j],a_[p][j]);
                negate=!negate;
            }
            const Int& pivot=a_[k][k];
            for (std::size_t i=k+1;i<n;++i)
                for (std::size_t j=k+1;j<n;++j)
                    a_[i][j]=(a_[i][j]*pivot-a_[i][k]*a_[k][j])/prev;
            prev=pivot;
        }
        det_=a_.back().back();
        if (negate) det_=-det_;
    }

    const Int& determinant() const noexcept { return det_; }

    std::optional<Solution> solve(std::vector<Int> b) const {
        const auto n=a_.size();
        if (b.size()!=n) throw std::invalid_argument("fraction-free RHS size");
        if (det_==0) return std::nullopt;
        Int denom=det_;
        if (denom<0) denom=-denom;
        Int prev=1;
        for (std::size_t k=0;k+1<n;++k) {
            std::swap(b[k],b[swaps_[k]]);
            const Int& pivot=a_[k][k];
            for (std::size_t i=k+1;i<n;++i) b[i]=(b[i]*pivot-a_[i][k]*b[k])/prev;
            prev=pivot;
        }
        for (std::size_t i=n;i-->0;) {
            Int z=b[i]*denom;
            for (std::size_t j=i+1;j<n;++j) z-=a_[i][j]*b[j];
            b[i]=z/a_[i][i];
        }
        return Solution{std::move(b),std::move(denom)};
    }
};

} // namespace eez::daily
