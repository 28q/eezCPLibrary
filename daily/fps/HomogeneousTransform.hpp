#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/HomogeneousTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/HomogeneousTransform.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// For n+1 coefficients, substitute (aX+bY,cX+dY) into the homogeneous
// degree-n form. Trailing zeros contribute to the choice of degree.
struct HomogeneousTransform {
    mint a=1,b=0,c=0,d=1;

    HomogeneousTransform operator*(const HomogeneousTransform& r) const {
        return {a*r.a+b*r.c,a*r.b+b*r.d,c*r.a+d*r.c,c*r.b+d*r.d};
    }
    HomogeneousTransform pow(std::uint64_t k) const {
        HomogeneousTransform p=*this,r;
        for (; k; k>>=1) {
            if (k&1) r=r*p;
            p=p*p;
        }
        return r;
    }
    Series operator()(const Series& f) const {
        if (f.size()<2) return f;
        if (c==0) {
            if (d==0) {
                Series g(f.size());
                g.back()=f.back();
                return g.shift(b).scale(a);
            }
            mint e=d.inv();
            return f.shift(b*e).scale(a*e)*d.pow(f.size()-1);
        }
        // (aX+b)/(cX+d) = u + (b-ud)/(cX+d).
        // Reversal clears the denominator, including when its constant is zero.
        mint u=a*c.inv();
        return f.shift(u).scale(b-u*d).rev().shift(d).scale(c);
    }
};
} // namespace eez::daily::fps998
