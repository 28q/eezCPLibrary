#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LinearConsistencyPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
struct LinearConsistencyResult {
    bool consistent;
    std::vector<F> particular,contradiction;
};

// Exact field. Reuses the same row operations for many right-hand sides.
template<class F>
class LinearConsistencyPlan {
    using I=std::size_t;
    using Row=std::vector<F>;
    I cols_;
    std::vector<Row> rref_, transform_;
    std::vector<I> pivots_;

    static F invert(F x) {
        if constexpr(requires { x.inv(); }) return x.inv();
        else return F{1}/x;
    }

public:
    LinearConsistencyPlan(I cols,std::vector<Row> a)
        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0})) {
        const auto m=rref_.size();
        for(I i=0;i<m;++i) {
            if(rref_[i].size()!=cols_) throw std::invalid_argument("ragged linear consistency matrix");
            transform_[i][i]=F{1};
        }
        for(I j=0;j<cols_ && pivots_.size()<m;++j) {
            const auto r=pivots_.size();
            auto p=r;
            while(p<m && rref_[p][j]==F{0}) ++p;
            if(p==m) continue;
            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);
            const auto inv=invert(rref_[r][j]);
            for(I q=j;q<cols_;++q) rref_[r][q]=rref_[r][q]*inv;
            for(auto& x:transform_[r]) x=x*inv;
            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {
                const auto x=rref_[i][j];
                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];
                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];
            }
            pivots_.push_back(j);
        }
    }

    I rank() const { return pivots_.size(); }

    // Inconsistent: y^T*A=0 and y^T*b=1, where y=contradiction.
    LinearConsistencyResult<F> solve(std::span<const F> b) const {
        const auto m=rref_.size(),r=rank();
        if(b.size()!=m) throw std::invalid_argument("linear consistency right-hand side size");
        Row x(cols_,F{0});
        for(I i=0;i<m;++i) {
            F z{0};
            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];
            if(i<r) x[pivots_[i]]=z;
            else if(!(z==F{0})) {
                auto y=transform_[i];
                const auto f=invert(z);
                for(auto& t:y) t=t*f;
                return {false,{},std::move(y)};
            }
        }
        return {true,std::move(x),{}};
    }

    std::vector<Row> right_kernel() const {
        std::vector<Row> basis;
        for(I i=0,p=0;i<cols_;++i)
            if(p<rank() && pivots_[p]==i) ++p;
            else {
                auto& v=basis.emplace_back(cols_,F{0});
                v[i]=F{1};
                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];
            }
        return basis;
    }

    std::vector<Row> left_kernel() const {
        return {transform_.begin()+rank(),transform_.end()};
    }
};
}  // namespace eez::daily
