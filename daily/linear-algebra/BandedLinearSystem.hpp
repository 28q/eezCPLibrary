#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BandedLinearSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BandedLinearSystem.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Row i stores the clipped columns [max(0,i-lower), min(n,i+upper+1)).
template<class F>
class BandedLinearSystem {
    struct Step {
        std::size_t pivot = 0;
        F inverse = F{0};
        std::vector<F> factors;
    };
    std::vector<Step> steps_;
    std::vector<std::map<std::size_t,F>> u_;
    F det_{1};
public:
    BandedLinearSystem(const std::vector<std::vector<F>>& rows, std::size_t lower, std::size_t upper)
        : steps_(rows.size()), u_(rows.size()) {
        const auto n = rows.size();
        const F zero{0};
        for (std::size_t i=0; i<n; ++i) {
            const auto begin = i - std::min(i,lower), end = i + 1 + std::min(n-i-1,upper);
            if (rows[i].size() != end-begin) throw std::invalid_argument("incorrect band row length");
            for (std::size_t j=begin; j<end; ++j)
                if (!(rows[i][j-begin]==zero)) u_[i].emplace_hint(u_[i].end(),j,rows[i][j-begin]);
        }
        for (std::size_t i=0; i<n; ++i) {
            const auto end = i+1+std::min(n-i-1,lower);
            auto p=i;
            while(p<end && !u_[p].contains(i)) ++p;
            if(p==end) { det_=zero; return; }
            if(p!=i) {
                u_[i].swap(u_[p]);
                det_=zero-det_;
            }
            auto& step=steps_[i];
            const auto pivot=u_[i].find(i);
            det_=det_*pivot->second;
            step.pivot=p;
            step.inverse=F{1}/pivot->second;
            step.factors.assign(end-i-1,zero);
            for(auto j=i+1;j<end;++j) {
                const auto a=u_[j].find(i);
                if(a==u_[j].end()) continue;
                const auto c=a->second*step.inverse;
                step.factors[j-i-1]=c;
                u_[j].erase(a);
                for(auto t=std::next(pivot);t!=u_[i].end();++t) {
                    const auto b=u_[j].lower_bound(t->first);
                    const bool exists=b!=u_[j].end() && b->first==t->first;
                    const auto v=(exists?b->second:zero)-c*t->second;
                    if(exists) {
                        if(v==zero) u_[j].erase(b);
                        else b->second=v;
                    } else if(!(v==zero)) u_[j].emplace_hint(b,t->first,v);
                }
            }
        }
    }

    const F& determinant() const { return det_; }

    std::optional<std::vector<F>> solve(std::span<const F> rhs) const {
        const auto n=u_.size();
        if(rhs.size()!=n) throw std::invalid_argument("incorrect band RHS length");
        if(det_==F{0}) return std::nullopt;
        std::vector<F> b(rhs.begin(),rhs.end());
        for(std::size_t i=0;i<n;++i) {
            const auto& step=steps_[i];
            std::swap(b[i],b[step.pivot]);
            for(std::size_t j=0;j<step.factors.size();++j)
                b[i+j+1]=b[i+j+1]-step.factors[j]*b[i];
        }
        for(auto i=n;i-- >0;) {
            for(auto t=std::next(u_[i].begin());t!=u_[i].end();++t)
                b[i]=b[i]-t->second*b[t->first];
            b[i]=b[i]*steps_[i].inverse;
        }
        return b;
    }
};
}  // namespace eez::daily
