#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricJacobiEigen.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricJacobiEigen.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class SymmetricEigenStatus { converged,sweep_limit,overflow };
struct SymmetricJacobiEigen {
    std::vector<long double> eigenvalues;
    std::vector<std::vector<long double>> eigenvectors; // eigenvectors[j][i]
    long double max_scaled_off_diagonal=0;
    std::size_t sweeps=0;
    SymmetricEigenStatus status=SymmetricEigenStatus::sweep_limit;
};

// Real symmetric dense eigendecomposition by orthogonal Jacobi rotations.
inline SymmetricJacobiEigen symmetric_jacobi_eigen(std::vector<std::vector<long double>> a,
        long double tolerance=1e-14L,std::size_t max_sweeps=80) {
    using R=long double;
    using V=std::vector<R>;
    const auto n=a.size();
    if (!(tolerance>0&&tolerance<1)) throw std::invalid_argument("invalid Jacobi eigen tolerance");
    R scale=0;
    for (const auto& row:a) {
        if (row.size()!=n) throw std::invalid_argument("Jacobi eigen needs square matrix");
        for (const R x:row) {
            if (!std::isfinite(x)) throw std::invalid_argument("nonfinite Jacobi eigen input");
            scale=std::max(scale,std::abs(x));
        }
    }
    for (std::size_t i=0;i<n;++i)
        for (std::size_t j=i+1;j<n;++j)
            if (a[i][j]!=a[j][i]) throw std::invalid_argument("Jacobi eigen requires symmetry");
    if (scale)
        for (auto& row:a) for (auto& x:row) x/=scale;
    std::vector<V> v(n,V(n));
    for (std::size_t i=0;i<n;++i) v[i][i]=1;
    SymmetricJacobiEigen out;
    const auto off=[&]{
        R peak=0;
        for (std::size_t i=0;i<n;++i)
            for (std::size_t j=i+1;j<n;++j) peak=std::max(peak,std::abs(a[i][j]));
        return peak;
    };
    out.max_scaled_off_diagonal=off();
    while (out.sweeps<max_sweeps&&out.max_scaled_off_diagonal>tolerance) {
        for (std::size_t p=0;p<n;++p) for (std::size_t q=p+1;q<n;++q) {
            const R cross=a[p][q];
            if (std::abs(cross)<=tolerance) continue;
            const R delta=(a[q][q]-a[p][p])/2;
            const R t=cross/(delta+std::copysign(std::hypot(delta,cross),delta));
            const R c=1/std::sqrt(1+t*t),s=c*t;
            a[p][p]-=t*cross;
            a[q][q]+=t*cross;
            a[p][q]=a[q][p]=0;
            for (std::size_t k=0;k<n;++k) {
                if (k!=p&&k!=q) {
                    const R x=a[k][p],y=a[k][q];
                    a[k][p]=a[p][k]=c*x-s*y;
                    a[k][q]=a[q][k]=s*x+c*y;
                }
                const R x=v[p][k],y=v[q][k];
                v[p][k]=c*x-s*y;
                v[q][k]=s*x+c*y;
            }
        }
        ++out.sweeps;
        out.max_scaled_off_diagonal=off();
    }
    if (out.max_scaled_off_diagonal<=tolerance) out.status=SymmetricEigenStatus::converged;
    std::vector<std::size_t> order(n);
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto x,auto y){return a[x][x]<a[y][y];});
    out.eigenvalues.reserve(n);
    out.eigenvectors.reserve(n);
    for (const auto j:order) {
        const R eigenvalue=a[j][j]*scale;
        if (!std::isfinite(eigenvalue)) {
            out.status=SymmetricEigenStatus::overflow;
            out.eigenvalues.clear();
            out.eigenvectors.clear();
            return out;
        }
        out.eigenvalues.push_back(eigenvalue);
        out.eigenvectors.push_back(std::move(v[j]));
    }
    return out;
}

} // namespace eez::daily
