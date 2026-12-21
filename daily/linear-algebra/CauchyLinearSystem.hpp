#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CauchyLinearSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CauchyLinearSystem.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Structured square system A[i,j]=1/(x[i]-y[j]), over an exact field.
template<class Field>
class CauchyLinearSystem {
    std::vector<Field> x_,y_,left_,right_;
    Field det_{1};

public:
    CauchyLinearSystem(std::vector<Field> x,std::vector<Field> y):x_(std::move(x)),y_(std::move(y)) {
        const auto n=size();
        if (y_.size()!=n) throw std::invalid_argument("Cauchy node counts");
        const Field one{1},zero{};
        left_.assign(n,one);
        right_.assign(n,one);
        std::vector<Field> dx(n,one),dy(n,one);
        Field denominator{1};
        for (std::size_t i=0;i<n;++i) {
            for (std::size_t j=i+1;j<n;++j) {
                const Field a=x_[j]-x_[i],b=y_[j]-y_[i];
                if (a==zero||b==zero) throw std::invalid_argument("repeated Cauchy node");
                dx[i]=dx[i]*(zero-a);
                dx[j]=dx[j]*a;
                dy[i]=dy[i]*(zero-b);
                dy[j]=dy[j]*b;
                det_=det_*a*(zero-b);
            }
            for (std::size_t j=0;j<n;++j) {
                const Field a=x_[i]-y_[j];
                if (a==zero) throw std::invalid_argument("overlapping Cauchy nodes");
                left_[i]=left_[i]*a;
                right_[j]=right_[j]*(zero-a);
            }
            denominator=denominator*left_[i];
        }
        det_=det_/denominator;
        for (std::size_t i=0;i<n;++i) {
            left_[i]=left_[i]/dx[i];
            right_[i]=right_[i]/dy[i];
        }
    }

    std::size_t size() const noexcept { return x_.size(); }
    const Field& determinant() const noexcept { return det_; }

    // Row j corresponds to y[j] and column i to x[i] in the inverse.
    Field inverse_entry(std::size_t j,std::size_t i) const {
        if (i>=size()||j>=size()) throw std::out_of_range("Cauchy inverse entry");
        return right_[j]*left_[i]/(y_[j]-x_[i]);
    }

    std::vector<Field> solve(std::span<const Field> rhs) const {
        const auto n=size();
        if (rhs.size()!=n) throw std::invalid_argument("Cauchy RHS size");
        std::vector<Field> weighted(n),out(n),delta(n),prefix(n+1,Field{1});
        for (std::size_t i=0;i<n;++i) weighted[i]=left_[i]*rhs[i];
        for (std::size_t j=0;j<n;++j) {
            for (std::size_t i=0;i<n;++i) {
                delta[i]=y_[j]-x_[i];
                prefix[i+1]=prefix[i]*delta[i];
            }
            Field inv=Field{1}/prefix[n],sum{};
            for (std::size_t i=n;i-->0;) {
                sum=sum+weighted[i]*(prefix[i]*inv);
                inv=inv*delta[i];
            }
            out[j]=right_[j]*sum;
        }
        return out;
    }
};

} // namespace eez::daily
