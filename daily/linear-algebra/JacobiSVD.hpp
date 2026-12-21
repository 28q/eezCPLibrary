#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/JacobiSVD.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/JacobiSVD.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct JacobiSVDOptions {
    long double rank_tolerance=1e-12L;
    long double orthogonality_tolerance=64*std::numeric_limits<long double>::epsilon();
    std::size_t max_sweeps=64;
};

// One-sided Jacobi. Stores singular vectors only for the selected numerical rank.
class JacobiSVD {
    using R=long double;
    using V=std::vector<R>;
    std::size_t rows_,cols_;
    bool converged_=true;
    V values_;
    std::vector<V> left_,right_;

public:
    JacobiSVD(std::size_t columns,const std::vector<V>& a,JacobiSVDOptions options={})
        : rows_(a.size()),cols_(columns) {
        if(!(options.rank_tolerance>=0 && options.rank_tolerance<1) ||
           !(options.orthogonality_tolerance>0 && options.orthogonality_tolerance<1))
            throw std::invalid_argument("invalid Jacobi SVD tolerances");
        const auto d=std::min(rows_,cols_),m=std::max(rows_,cols_);
        values_.resize(d,0);
        R scale=0;
        for(const auto& row:a) {
            if(row.size()!=cols_) throw std::invalid_argument("ragged Jacobi SVD matrix");
            for(auto x:row) {
                if(!std::isfinite(x)) throw std::invalid_argument("nonfinite Jacobi SVD matrix");
                scale=std::max(scale,std::abs(x));
            }
        }
        if(!scale) return;
        std::vector<V> b(d,V(m)),v(d,V(d));
        const bool transposed=rows_<cols_;
        for(std::size_t i=0;i<d;++i) {
            v[i][i]=1;
            for(std::size_t j=0;j<m;++j) b[i][j]=(transposed?a[i][j]:a[j][i])/scale;
        }
        const auto negligible=options.rank_tolerance*options.rank_tolerance;
        const auto sweep=[&](bool rotate) {
            bool complete=true;
            for(std::size_t p=0;p<d;++p) for(auto q=p+1;q<d;++q) {
                R aa=0,bb=0,ab=0;
                for(std::size_t i=0;i<m;++i) {
                    aa=std::fma(b[p][i],b[p][i],aa);
                    bb=std::fma(b[q][i],b[q][i],bb);
                    ab=std::fma(b[p][i],b[q][i],ab);
                }
                if(std::min(aa,bb)<=negligible ||
                   std::abs(ab)<=options.orthogonality_tolerance*std::sqrt(aa)*std::sqrt(bb)) continue;
                if(!rotate) return false;
                complete=false;
                const auto delta=(bb-aa)/2;
                const auto t=delta==0?std::copysign(R{1},ab):
                    std::copysign(R{1},delta)*(ab/(std::abs(delta)+std::hypot(delta,ab)));
                const auto c=1/std::sqrt(1+t*t),s=c*t;
                const auto spin=[&](V& x,V& y) {
                    for(std::size_t i=0;i<x.size();++i) {
                        const auto a0=x[i],b0=y[i];
                        x[i]=std::fma(-s,b0,c*a0);
                        y[i]=std::fma(s,a0,c*b0);
                    }
                };
                spin(b[p],b[q]);spin(v[p],v[q]);
            }
            return complete;
        };
        converged_=false;
        for(std::size_t i=0;i<options.max_sweeps;++i)
            if(sweep(true)) { converged_=true;break; }
        if(!converged_) converged_=sweep(false);
        V norm(d,0);
        for(std::size_t i=0;i<d;++i) for(auto x:b[i]) norm[i]=std::hypot(norm[i],x);
        std::vector<std::size_t> index(d);
        std::iota(index.begin(),index.end(),0);
        std::stable_sort(index.begin(),index.end(),[&](auto p,auto q){return norm[p]>norm[q];});
        const auto min_norm=options.rank_tolerance*norm[index[0]];
        for(std::size_t i=0;i<d;++i) {
            const auto k=index[i];
            values_[i]=norm[k]*scale;
            if(!std::isfinite(values_[i])) throw std::overflow_error("singular value overflows");
            if(norm[k]<=min_norm || !values_[i]) continue;
            for(auto& x:b[k]) x/=norm[k];
            if(transposed) {
                left_.push_back(std::move(v[k]));right_.push_back(std::move(b[k]));
            } else {
                left_.push_back(std::move(b[k]));right_.push_back(std::move(v[k]));
            }
        }
    }

    bool converged() const { return converged_; }
    std::size_t rank() const { return left_.size(); }
    const V& singular_values() const { return values_; }
    const std::vector<V>& left_vectors() const { return left_; }
    const std::vector<V>& right_vectors() const { return right_; }

    V solve_least_squares(std::span<const R> b) const {
        if(b.size()!=rows_) throw std::invalid_argument("SVD right-hand side length mismatch");
        for(auto x:b) if(!std::isfinite(x)) throw std::invalid_argument("nonfinite SVD right-hand side");
        if(!converged_) throw std::domain_error("Jacobi SVD did not converge");
        V x(cols_,0);
        for(std::size_t k=0;k<rank();++k) {
            R projection=0;
            for(std::size_t i=0;i<rows_;++i) projection=std::fma(left_[k][i],b[i],projection);
            projection/=values_[k];
            for(std::size_t i=0;i<cols_;++i) x[i]=std::fma(projection,right_[k][i],x[i]);
        }
        for(auto v:x) if(!std::isfinite(v)) throw std::overflow_error("SVD solution overflows");
        return x;
    }
};
}  // namespace eez::daily
