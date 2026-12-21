#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ContinuedFraction.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ContinuedFraction.hpp.html
#include "PolynomialTools.hpp"

namespace eez::daily::fps998 {
namespace continuant_detail {
struct Matrix {
    Series a,b,c,d;
    Matrix operator*(const Matrix& r) const {
        Matrix m{a*r.a+b*r.c,a*r.b+b*r.d,c*r.a+d*r.c,c*r.b+d*r.d};
        m.a.trim();
        m.b.trim();
        m.c.trim();
        m.d.trim();
        return m;
    }
};
template<class Leaf>
Matrix product(usize l,usize r,const Leaf& leaf) {
    if (l==r) return {{1},{},{},{1}};
    if (r-l==1) return leaf(l);
    const usize m=l+(r-l)/2;
    return product(l,m,leaf)*product(m,r,leaf);
}
} // namespace continuant_detail

// A[0] + B[0]/(A[1] + B[1]/(...)), evaluated without divisions.
inline Fraction continued_fraction(std::span<const Series> a,std::span<const Series> b) {
    if (a.empty() || b.size()!=a.size()-1)
        throw std::invalid_argument("continued fraction dimensions");
    auto m=continuant_detail::product(0,a.size(),[&](usize i) {
        return continuant_detail::Matrix{a[i],i<b.size() ? b[i] : Series{},{1},{}};
    });
    m.a.trim();
    m.c.trim();
    return {std::move(m.a),std::move(m.c)};
}

// P_0=1, P_1=A[0], P_{i+1}=A[i] P_i + B[i-1] P_{i-1}.
inline Series continuant(std::span<const Series> a,std::span<const Series> b) {
    if (a.empty() && b.empty()) return {1};
    return continued_fraction(a,b).first;
}
} // namespace eez::daily::fps998
