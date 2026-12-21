#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricInertia.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricInertia.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
struct SymmetricInertia {
    std::size_t positive=0,negative=0,zero=0;
    // An empty vector means there is no direction of this kind.
    std::vector<F> positive_direction,negative_direction,kernel_direction;
};

// Exact congruence reduction over an ordered field.
template<class F>
SymmetricInertia<F> symmetric_inertia(std::vector<std::vector<F>> a) {
    const auto n=a.size();
    for(const auto& row:a) if(row.size()!=n) throw std::invalid_argument("inertia matrix must be square");
    for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)
        if(!(a[i][j]==a[j][i])) throw std::invalid_argument("inertia matrix must be symmetric");
    const F zero{0};
    std::vector<std::vector<F>> basis(n,std::vector<F>(n,zero));
    for(std::size_t i=0;i<n;++i) basis[i][i]=F{1};
    SymmetricInertia<F> result;
    std::size_t k=0;
    for(;k<n;++k) {
        auto p=k;
        while(p<n && a[p][p]==zero) ++p;
        if(p==n) {
            auto q=n;
            for(auto i=k;i<n && q==n;++i) for(auto j=i+1;j<n;++j)
                if(!(a[i][j]==zero)) { p=i;q=j;break; }
            if(q==n) break;
            for(auto& row:a) row[p]=row[p]+row[q];
            for(std::size_t j=0;j<n;++j) {
                a[p][j]=a[p][j]+a[q][j];
                basis[p][j]=basis[p][j]+basis[q][j];
            }
        }
        if(p!=k) {
            a[k].swap(a[p]);
            for(auto& row:a) std::swap(row[k],row[p]);
            basis[k].swap(basis[p]);
        }
        const auto pivot=a[k][k];
        if(pivot<zero) {
            ++result.negative;
            if(result.negative_direction.empty()) result.negative_direction=basis[k];
        } else {
            ++result.positive;
            if(result.positive_direction.empty()) result.positive_direction=basis[k];
        }
        for(auto i=k+1;i<n;++i) {
            const auto ratio=a[k][i]/pivot;
            for(auto j=i;j<n;++j) {
                a[i][j]=a[i][j]-ratio*a[k][j];
                a[j][i]=a[i][j];
            }
            for(std::size_t j=0;j<n;++j) basis[i][j]=basis[i][j]-ratio*basis[k][j];
        }
        for(auto j=k+1;j<n;++j) a[k][j]=a[j][k]=zero;
    }
    result.zero=n-k;
    if(k<n) result.kernel_direction=std::move(basis[k]);
    return result;
}
}  // namespace eez::daily
