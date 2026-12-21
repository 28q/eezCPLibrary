#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexLinearProgram.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexLinearProgram.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class LinearProgramStatus { Optimal, Infeasible, Unbounded, NumericalLimit };
struct LinearProgramResult {
    LinearProgramStatus status;
    long double value=0;
    std::vector<long double> x,ray;
};

namespace simplex_lp_detail {
class Solver {
    using R=long double;
    using I=std::size_t;
    const I m_,n_,art_;
    I remaining_;
    const R tol_;
    std::vector<I> basic_,nonbasic_;
    std::vector<std::vector<R>> d_;
    R scale_=1;

    bool pivot(I r,I s) {
        if(!remaining_) return false;
        --remaining_;
        const R inv=1/d_[r][s];
        for(I i=0;i<m_+2;++i) if(i!=r) {
            const auto k=d_[i][s]*inv;
            for(I j=0;j<n_+2;++j) if(j!=s) d_[i][j]-=d_[r][j]*k;
            d_[i][s]=-k;
        }
        for(I j=0;j<n_+2;++j) if(j!=s) d_[r][j]*=inv;
        d_[r][s]=inv;
        std::swap(basic_[r],nonbasic_[s]);
        for(const auto& row:d_) for(const auto x:row) if(!std::isfinite(x)) return false;
        return true;
    }

    LinearProgramStatus optimize(I objective,I& entering) {
        for(;;) {
            entering=n_+1;
            for(I j=0;j<=n_;++j) {
                if(nonbasic_[j]==art_ || d_[objective][j]>=-tol_) continue;
                if(entering==n_+1 || nonbasic_[j]<nonbasic_[entering]) entering=j;
            }
            if(entering==n_+1) return LinearProgramStatus::Optimal;
            I leaving=m_;
            R best=0;
            for(I i=0;i<m_;++i) if(d_[i][entering]>tol_) {
                const auto r=std::max(R{0},d_[i][n_+1])/d_[i][entering];
                if(!std::isfinite(r)) return LinearProgramStatus::NumericalLimit;
                if(leaving==m_ || r<best-tol_ || (std::abs(r-best)<=tol_ && basic_[i]<basic_[leaving])) {
                    leaving=i;best=r;
                }
            }
            if(leaving==m_) return LinearProgramStatus::Unbounded;
            if(!pivot(leaving,entering)) return LinearProgramStatus::NumericalLimit;
        }
    }

    std::vector<R> current_point() const {
        std::vector<R> x(n_);
        for(I i=0;i<m_;++i) if(basic_[i]<n_) x[basic_[i]]=std::max(R{0},d_[i][n_+1]);
        return x;
    }

public:
    Solver(const std::vector<std::vector<R>>& a,const std::vector<R>& b,const std::vector<R>& c,
           R tol,I iterations)
        : m_(b.size()),n_(c.size()),art_(m_+n_),remaining_(iterations),tol_(tol),
          basic_(m_),nonbasic_(n_+1),d_(m_+2,std::vector<R>(n_+2)) {
        for(I i=0;i<m_;++i) {
            R scale=0;
            for(auto v:a[i]) scale=std::max(scale,std::abs(v));
            if(!scale) scale=1;
            if(!std::isfinite(b[i]/scale)) scale=std::max(scale,std::abs(b[i]));
            for(I j=0;j<n_;++j) d_[i][j]=a[i][j]/scale;
            d_[i][n_]=-1;
            d_[i][n_+1]=b[i]/scale;
            basic_[i]=n_+i;
        }
        scale_=0;
        for(auto v:c) scale_=std::max(scale_,std::abs(v));
        if(!scale_) scale_=1;
        for(I j=0;j<n_;++j) {
            nonbasic_[j]=j;
            d_[m_][j]=-c[j]/scale_;
        }
        nonbasic_[n_]=art_;
        d_[m_+1][n_]=1;
    }

    LinearProgramResult solve() {
        const auto limit=LinearProgramResult{LinearProgramStatus::NumericalLimit,0,{},{}};
        I leaving=m_,entering=0;
        for(I i=0;i<m_;++i)
            if(d_[i][n_+1]<-tol_ && (leaving==m_ || d_[i][n_+1]<d_[leaving][n_+1])) leaving=i;
        if(leaving!=m_) {
            if(!pivot(leaving,n_)) return limit;
            if(optimize(m_+1,entering)!=LinearProgramStatus::Optimal) return limit;
            const auto phase=d_[m_+1][n_+1];
            if(phase<-tol_) return {LinearProgramStatus::Infeasible,0,{},{}};
            if(phase>tol_) return limit;
            for(I i=0;i<m_;++i) if(basic_[i]==art_) {
                I s=n_+1;
                for(I j=0;j<=n_;++j) if(std::abs(d_[i][j])>tol_ &&
                    (s==n_+1 || nonbasic_[j]<nonbasic_[s])) s=j;
                if(s!=n_+1 && !pivot(i,s)) return limit;
            }
        }
        const auto status=optimize(m_,entering);
        if(status==LinearProgramStatus::Optimal) {
            const auto value=d_[m_][n_+1]*scale_;
            if(!std::isfinite(value)) return limit;
            return {status,value,current_point(),{}};
        }
        if(status==LinearProgramStatus::Unbounded) {
            auto ray=std::vector<R>(n_,0);
            if(nonbasic_[entering]<n_) ray[nonbasic_[entering]]=1;
            for(I i=0;i<m_;++i)
                if(basic_[i]<n_) ray[basic_[i]]=std::max(R{0},-d_[i][entering]);
            return {status,0,current_point(),std::move(ray)};
        }
        return limit;
    }
};
}  // namespace simplex_lp_detail

// Maximize c*x subject to A*x <= b and x >= 0.
inline LinearProgramResult simplex_linear_program(
    const std::vector<std::vector<long double>>& a,const std::vector<long double>& b,
    const std::vector<long double>& c,long double tolerance=1e-12L,std::size_t max_pivots=100000) {
    constexpr auto max=std::numeric_limits<std::size_t>::max();
    if(a.size()!=b.size() || !(tolerance>0 && tolerance<1) || b.size()>max-2 ||
       c.size()>max-2-b.size()) throw std::invalid_argument("invalid simplex dimensions or tolerance");
    for(const auto& row:a) {
        if(row.size()!=c.size()) throw std::invalid_argument("ragged simplex matrix");
        for(const auto x:row) if(!std::isfinite(x)) throw std::invalid_argument("nonfinite simplex input");
    }
    for(const auto x:b) if(!std::isfinite(x)) throw std::invalid_argument("nonfinite simplex RHS");
    for(const auto x:c) if(!std::isfinite(x)) throw std::invalid_argument("nonfinite simplex objective");
    for(std::size_t i=0;i<a.size();++i)
        if(b[i]<0 && std::all_of(a[i].begin(),a[i].end(),[](long double x){return x==0;}))
            return {LinearProgramStatus::Infeasible,0,{},{}};
    return simplex_lp_detail::Solver(a,b,c,tolerance,max_pivots).solve();
}
}  // namespace eez::daily
