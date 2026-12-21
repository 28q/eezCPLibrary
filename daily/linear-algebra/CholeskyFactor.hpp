#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CholeskyFactor.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CholeskyFactor.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class CholeskyFactor {
    using R=long double;
    std::vector<std::vector<R>> l_;

public:
    // Symmetric positive definite finite matrix. Pivot tolerance is after max-entry scaling.
    explicit CholeskyFactor(const std::vector<std::vector<R>>& a,R pivot_tolerance=0) : l_(a.size()) {
        if(!(pivot_tolerance>=0 && pivot_tolerance<1)) throw std::invalid_argument("invalid Cholesky tolerance");
        const auto n=a.size();
        if(!n) return;
        R scale=0;
        for(const auto& row:a) {
            if(row.size()!=n) throw std::invalid_argument("Cholesky matrix must be square");
            for(auto x:row) {
                if(!std::isfinite(x)) throw std::invalid_argument("nonfinite Cholesky matrix");
                scale=std::max(scale,std::abs(x));
            }
        }
        if(!scale) throw std::domain_error("Cholesky matrix must be positive definite");
        for(std::size_t i=0;i<n;++i) {
            l_[i].resize(i+1);
            for(std::size_t j=0;j<=i;++j) {
                if(a[i][j]!=a[j][i]) throw std::invalid_argument("Cholesky matrix must be symmetric");
                auto v=a[i][j]/scale;
                for(std::size_t k=0;k<j;++k) v=std::fma(-l_[i][k],l_[j][k],v);
                if(i==j && !(v>pivot_tolerance)) throw std::domain_error("nonpositive Cholesky pivot");
                l_[i][j]=i==j?std::sqrt(v):v/l_[j][j];
                if(!std::isfinite(l_[i][j])) throw std::overflow_error("Cholesky factor overflows");
            }
        }
        const auto factor=std::sqrt(scale);
        for(auto& row:l_) for(auto& v:row) v*=factor;
        for(std::size_t i=0;i<n;++i) if(!(l_[i][i]>0)) throw std::underflow_error("Cholesky pivot underflows");
    }

    std::size_t size() const { return l_.size(); }
    const std::vector<std::vector<R>>& lower() const { return l_; }

    R log_determinant() const {
        R out=0;
        for(std::size_t i=0;i<size();++i) out+=2*std::log(l_[i][i]);
        return out;
    }

    std::vector<R> solve(std::span<const R> rhs) const {
        const auto n=size();
        if(rhs.size()!=n) throw std::invalid_argument("Cholesky RHS length mismatch");
        std::vector<R> x(rhs.begin(),rhs.end());
        for(auto v:x) if(!std::isfinite(v)) throw std::invalid_argument("nonfinite Cholesky RHS");
        for(std::size_t i=0;i<n;++i) {
            for(std::size_t j=0;j<i;++j) x[i]=std::fma(-l_[i][j],x[j],x[i]);
            x[i]/=l_[i][i];
            if(!std::isfinite(x[i])) throw std::overflow_error("Cholesky solution overflows");
        }
        for(auto i=n;i-- >0;) {
            for(auto j=i+1;j<n;++j) x[i]=std::fma(-l_[j][i],x[j],x[i]);
            x[i]/=l_[i][i];
            if(!std::isfinite(x[i])) throw std::overflow_error("Cholesky solution overflows");
        }
        return x;
    }

    // Apply A +/- vv^T in O(n^2). On failed factorization, this object is unchanged.
    bool rank_one_change(std::span<const R> v,bool downdate=false) {
        const auto n=size();
        if(v.size()!=n) throw std::invalid_argument("Cholesky update length mismatch");
        std::vector<R> x(v.begin(),v.end());
        for(auto y:x) if(!std::isfinite(y)) throw std::invalid_argument("nonfinite Cholesky update");
        auto lower=l_;
        for(std::size_t k=0;k<n;++k) {
            const auto diag=lower[k][k],s=x[k]/diag;
            R c=0,r=0;
            if(downdate) {
                const auto t=std::abs(s);
                if(!(t<1)) return false;
                c=std::sqrt((1-t)*(1+t));
                r=diag*c;
            } else {
                r=std::hypot(diag,x[k]);
                c=r/diag;
            }
            if(!(r>0 && c>0 && std::isfinite(r) && std::isfinite(c))) return false;
            lower[k][k]=r;
            for(auto i=k+1;i<n;++i) {
                lower[i][k]=std::fma(downdate?-s:s,x[i],lower[i][k])/c;
                x[i]=std::fma(-s,lower[i][k],c*x[i]);
                if(!std::isfinite(lower[i][k]) || !std::isfinite(x[i])) return false;
            }
        }
        l_.swap(lower);
        return true;
    }
};
}  // namespace eez::daily
