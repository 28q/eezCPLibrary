#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrixExponential.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrixExponential.hpp.html
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class MatrixExponentialStatus { success,scaling_limit,arithmetic_failure };

struct DenseMatrixExponential {
    std::vector<std::vector<long double>> value;
    std::size_t required_squarings=0;
    MatrixExponentialStatus status=MatrixExponentialStatus::arithmetic_failure;
};

// Scaling and squaring with the [8/8] Padé approximant on ||scaled A||_inf <= 1/2.
inline DenseMatrixExponential dense_matrix_exponential(
        std::vector<std::vector<long double>> a,std::size_t max_squarings=64) {
    using R=long double;
    using V=std::vector<R>;
    using Mat=std::vector<V>;
    const auto n=a.size();
    R peak=0;
    for (const auto& row:a) {
        if (row.size()!=n) throw std::invalid_argument("matrix exponential needs square matrix");
        for (const auto x:row) {
            if (!std::isfinite(x)) throw std::invalid_argument("nonfinite matrix exponential input");
            peak=std::max(peak,std::abs(x));
        }
    }
    Mat even(n,V(n));
    for (std::size_t i=0;i<n;++i) even[i][i]=1;
    if (!peak) return {std::move(even),0,MatrixExponentialStatus::success};

    R relative_norm=0;
    for (const auto& row:a) {
        R sum=0;
        for (const auto x:row) sum+=std::abs(x)/peak;
        relative_norm=std::max(relative_norm,sum);
    }
    int e1=0,e2=0;
    const R peak_fraction=std::frexp(peak,&e1);
    const R norm_fraction=std::frexp(relative_norm*peak_fraction,&e2);
    const int steps=std::max(0,e1+e2+(norm_fraction>0.5L?1:0));
    DenseMatrixExponential result;
    result.required_squarings=static_cast<std::size_t>(steps);
    if (result.required_squarings>max_squarings) {
        result.status=MatrixExponentialStatus::scaling_limit;
        return result;
    }
    for (auto& row:a) for (auto& x:row) x=std::scalbn(x,-steps);

    const auto multiply=[&](const Mat& x,const Mat& y) {
        Mat out(n,V(n));
        for (std::size_t i=0;i<n;++i)
            for (std::size_t k=0;k<n;++k)
                for (std::size_t j=0;j<n;++j) out[i][j]+=x[i][k]*y[k][j];
        return out;
    };
    const auto finite=[](const Mat& x) {
        for (const auto& row:x)
            for (const auto v:row) if (!std::isfinite(v)) return false;
        return true;
    };
    const auto add_scaled=[&](Mat& dst,const Mat& src,R scalar) {
        for (std::size_t i=0;i<n;++i)
            for (std::size_t j=0;j<n;++j) dst[i][j]+=src[i][j]*scalar;
    };
    constexpr unsigned degree=8;
    std::array<R,degree+1> coeff{1};
    for (unsigned k=1;k<=degree;++k)
        coeff[k]=coeff[k-1]*(degree-k+1)/(k*(2*degree-k+1));
    Mat odd_factor(n,V(n));
    for (std::size_t i=0;i<n;++i) odd_factor[i][i]=coeff[1];
    const auto a2=multiply(a,a);
    Mat power=a2;
    for (unsigned k=2;k<=degree;k+=2) {
        add_scaled(even,power,coeff[k]);
        if (k<degree) {
            add_scaled(odd_factor,power,coeff[k+1]);
            power=multiply(power,a2);
        }
    }
    const auto odd=multiply(a,odd_factor);
    Mat rhs=even;
    add_scaled(rhs,odd,1);
    add_scaled(even,odd,-1);

    // Solve (E-O)X=E+O with one pivoted elimination shared by all RHS columns.
    for (std::size_t k=0;k<n;++k) {
        auto pivot=k;
        for (std::size_t i=k+1;i<n;++i)
            if (std::abs(even[i][k])>std::abs(even[pivot][k])) pivot=i;
        if (even[pivot][k]==0||!std::isfinite(even[pivot][k])) return result;
        if (pivot!=k) { even[pivot].swap(even[k]);rhs[pivot].swap(rhs[k]); }
        for (std::size_t i=k+1;i<n;++i) {
            const R factor=even[i][k]/even[k][k];
            for (std::size_t j=k+1;j<n;++j) even[i][j]=std::fma(-factor,even[k][j],even[i][j]);
            for (std::size_t j=0;j<n;++j) rhs[i][j]=std::fma(-factor,rhs[k][j],rhs[i][j]);
        }
    }
    for (std::size_t i=n;i-->0;)
        for (std::size_t j=0;j<n;++j) {
            R v=rhs[i][j];
            for (std::size_t k=i+1;k<n;++k) v=std::fma(-even[i][k],rhs[k][j],v);
            rhs[i][j]=v/even[i][i];
        }
    if (!finite(rhs)) return result;
    for (int k=0;k<steps;++k) {
        rhs=multiply(rhs,rhs);
        if (!finite(rhs)) return result;
    }
    result.value=std::move(rhs);
    result.status=MatrixExponentialStatus::success;
    return result;
}

} // namespace eez::daily
