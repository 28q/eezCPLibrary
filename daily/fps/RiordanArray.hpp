#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RiordanArray.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/RiordanArray.hpp.html
#include "CountingSeries.hpp"
#include "SeriesComposition.hpp"

namespace eez::daily::fps998 {

// R[i,j] = [x^i] g(x) f(x)^j. The exponential convention multiplies this
// by i!/j!. Both conventions use ordinary coefficient vectors for g and f.
struct RiordanArray {
    Series g,f;

    Series apply(const Series& a) const {
        return g.mul(compose(a,f,a.size()),a.size());
    }
    Series transpose(const Series& a) const {
        auto w=a.rev().mul(g,a.size()).rev();
        return power_projection(f,w,a.size());
    }
    Series apply_egf(const Series& a) const {
        return from_egf(apply(to_egf(a)));
    }
    Series transpose_egf(const Series& a) const {
        return to_egf(transpose(from_egf(a)));
    }
    RiordanArray inverse(usize n) const {
        auto r=revert(f,n);
        return {compose(g,r,n).inv(n),std::move(r)};
    }
    // Returns the product of this matrix and b, to n rows.
    RiordanArray multiply(const RiordanArray& b,usize n) const {
        if (b.f.coeff(0)!=0) throw std::invalid_argument("Riordan argument constant");
        return {g.mul(compose(b.g,f,n),n),compose(b.f,f,n)};
    }
};

inline RiordanArray stirling_array(usize n,bool inverse=false) {
    if (n>ntt998::max_size/8) throw std::length_error("Stirling transform length");
    if (!n) return {{1},{}};
    if (inverse) return {{1},Series{1,1}.log(n)};
    auto f=counting_detail::factorial(n-1,true);
    f[0]=0;
    return {{1},std::move(f)};
}

// S(n,k) for the forward transform, signed s(n,k) for the inverse.
inline Series stirling_transform(const Series& a,bool inverse=false) {
    return stirling_array(a.size(),inverse).apply_egf(a);
}
inline Series to_falling_basis(const Series& f) {
    return stirling_array(f.size()).transpose_egf(f);
}
inline Series from_falling_basis(const Series& f) {
    return stirling_array(f.size(),true).transpose_egf(f);
}

// Connection coefficients between rising and falling factorials.
// L(n,k)=n!(n-1)!/(k!(k-1)!(n-k)!) for 1<=k<=n.
inline Series lah_transform(Series a,bool inverse=false) {
    if (a.size()<2) return a;
    const mint v=a[0];
    auto b=counting_detail::factorial(a.size()-1,true);
    a[0]=0;
    for (usize i=1; i<a.size(); ++i) a[i]*=b[i]*b[i-1];
    if (inverse) for (usize i=1; i<b.size(); i+=2) b[i]=-b[i];
    a=a.mul(b,a.size());
    a[0]=v;
    mint fact=1;
    for (usize i=1; i<a.size(); ++i) {
        a[i]*=fact;
        fact*=i;
        a[i]*=fact;
    }
    return a;
}
} // namespace eez::daily::fps998
