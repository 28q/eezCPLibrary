#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ReedSolomonDecode.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ReedSolomonDecode.hpp.html
#include "../linear-algebra/FieldLinearSystem.hpp"
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
struct ReedSolomonDecoded {
    std::vector<F> coefficients;
    std::vector<std::size_t> errors;
};

// Recover a degree < k polynomial from >= k+2e samples with <= e errors.
template<class F>
std::optional<ReedSolomonDecoded<F>> reed_solomon_decode(std::span<const F> x,
    std::span<const F> y,std::size_t k,std::size_t e) {
    const auto n=x.size();
    if(y.size()!=n || !k || k>n || e>(n-k)/2)
        throw std::invalid_argument("invalid Reed-Solomon decode dimensions");
    for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<i;++j)
        if(x[i]==x[j]) throw std::invalid_argument("duplicate Reed-Solomon evaluation point");
    const auto qsize=k+e,vars=qsize+e;
    if(vars>=std::vector<F>().max_size())
        throw std::length_error("Reed-Solomon system too large");
    DenseMatrix<F> a(n,vars+1);
    const F zero{0},one{1};
    for(std::size_t i=0;i<n;++i) {
        auto p=one;
        for(std::size_t j=0;j<qsize;++j) {
            a(i,j)=p;
            if(j<e) a(i,qsize+j)=zero-y[i]*p;
            if(j==e) a(i,vars)=y[i]*p;
            p=p*x[i];
        }
    }
    const auto reduced=field_rref(std::move(a),vars);
    const auto r=reduced.pivots.size();
    for(auto i=r;i<n;++i) if(!(reduced.matrix(i,vars)==zero)) return std::nullopt;
    std::vector<F> q(qsize,zero),locator(e+1,zero);
    locator[e]=one;
    for(std::size_t i=0;i<r;++i) {
        const auto j=reduced.pivots[i];
        const auto v=reduced.matrix(i,vars);
        if(j<qsize) q[j]=v;
        else locator[j-qsize]=v;
    }
    ReedSolomonDecoded<F> out{std::vector<F>(k,zero),{}};
    for(auto i=k;i-- >0;) {
        const auto t=q[e+i];
        out.coefficients[i]=t;
        for(std::size_t j=0;j<e;++j) q[i+j]=q[i+j]-t*locator[j];
    }
    for(std::size_t j=0;j<e;++j) if(!(q[j]==zero)) return std::nullopt;
    for(std::size_t i=0;i<n;++i) {
        F v{0};
        for(auto j=k;j-- >0;) v=v*x[i]+out.coefficients[j];
        if(!(v==y[i])) {
            out.errors.push_back(i);
            if(out.errors.size()>e) return std::nullopt;
        }
    }
    return out;
}
}  // namespace eez::daily
