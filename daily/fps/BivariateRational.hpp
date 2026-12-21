#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/BivariateRational.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/BivariateRational.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;
using BivariatePolynomial=std::vector<Series>; // a[i][j] is [x^i y^j] A.

namespace bivariate_rational_detail {
using Rows=BivariatePolynomial;
inline void shrink(Rows& a,usize n) {
    for (auto& row:a) {
        if (row.size()>n) row.resize(n);
        row.trim();
    }
    while (!a.empty() && a.back().empty()) a.pop_back();
}
inline Series pack(const Rows& a,usize stride) {
    if (a.empty()) return {};
    if (a.size()-1>(ntt998::max_size-a.back().size())/stride)
        throw std::length_error("packed rational polynomial");
    Series z(stride*(a.size()-1)+a.back().size());
    for (usize i=0; i<a.size(); ++i)
        std::copy(a[i].begin(),a[i].end(),z.begin()+i*stride);
    return z;
}
inline Rows extract(const Series& z,usize parity,usize n) {
    const usize stride=n+n-1;
    Rows out;
    for (usize i=parity*stride; i<z.size(); i+=2*stride) {
        out.emplace_back(z.begin()+i,z.begin()+std::min(z.size(),i+n));
        out.back().trim();
    }
    while (!out.empty() && out.back().empty()) out.pop_back();
    return out;
}
} // namespace bivariate_rational_detail

// Bostan-Mori in x over F[y]/(y^n). Padding the rows to 2*n-1 permits a
// single ordinary convolution for each product, with no carry between rows.
inline Series rational_slice(BivariatePolynomial p,BivariatePolynomial q,
                             std::uint64_t index,usize n) {
    using namespace bivariate_rational_detail;
    if (!n) return {};
    if (n>ntt998::max_size/2) throw std::length_error("rational slice width");
    if (q.empty() || q[0].coeff(0)==0) throw std::invalid_argument("denominator constant");
    shrink(p,n);
    shrink(q,n);
    const usize stride=2*n-1;
    while (index && !p.empty()) {
        // Coefficients of degree greater than the requested row are irrelevant.
        if (index<p.size()-1) p.resize(usize(index)+1);
        if (index<q.size()-1) q.resize(usize(index)+1);
        shrink(p,n);
        shrink(q,n);
        if (p.empty()) break;
        if (q.size()==1) return index<p.size() ? p[usize(index)].div(q[0],n) : Series(n);
        auto pos=pack(q,stride),neg=pos;
        for (usize i=1; i<q.size(); i+=2)
            for (usize j=0; j<q[i].size(); ++j) neg[i*stride+j]=-neg[i*stride+j];
        p=extract(pack(p,stride)*neg,index&1,n);
        q=extract(pos*neg,0,n);
        index>>=1;
    }
    return p.empty() ? Series(n) : p.front().div(q.front(),n);
}

// Time and memory depend on the requested y degree. Swap variables at the
// call site if the other direction has a smaller packed size.
inline mint bivariate_coefficient(const BivariatePolynomial& p,const BivariatePolynomial& q,
                                  std::uint64_t i,usize j) {
    if (j>=ntt998::max_size/2) throw std::length_error("rational column index");
    return rational_slice(p,q,i,j+1)[j];
}
} // namespace eez::daily::fps998
