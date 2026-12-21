#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineFunctions.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/OnlineFunctions.hpp.html
#include "OnlineSeries.hpp"
#include "../math/ModularSquareRoots.hpp"

namespace eez::daily::fps998 {

// Q[0]*C[t] = P[t] - [x^(t-1)] ((Q-Q[0])/x)*C.
class OnlineDivision {
    OnlineProduct product{0,ntt998::convolution};
    mint inv,prev;
    bool first=true;
public:
    mint push(mint p,mint q) {
        if (first) {
            inv=q.inv();
            first=false;
            return prev=p*inv;
        }
        auto rest=product.push(q,prev);
        return prev=(p-rest)*inv;
    }
};

namespace online_detail {
class IndexInverses {
    std::vector<mint> a{0};
public:
    std::pair<usize,mint> next() {
        const usize n=a.size();
        if (n>=ntt998::mod) throw std::length_error("online precision");
        a.push_back(n==1 ? mint(1) : -mint(ntt998::mod/n)*a[ntt998::mod%n]);
        return {n,a.back()};
    }
};
} // namespace online_detail

// D log(f) = Df/f, D=x*d/dx. No lookahead needed.
class OnlineLog {
    OnlineDivision quotient;
    online_detail::IndexInverses indices;
    bool first=true;
public:
    mint push(mint x) {
        if (first) {
            if (x!=1) throw std::invalid_argument("log needs constant one");
            first=false;
            return quotient.push(0,1);
        }
        auto [t,inv]=indices.next();
        return quotient.push(x*t,x)*inv;
    }
};

class OnlinePower {
    OnlineLog log;
    OnlineExp exp;
    mint alpha;
public:
    explicit OnlinePower(mint exponent) : alpha(exponent) {}
    mint push(mint x) { return exp.push(alpha*log.push(x)); }
};

// Nonzero constant is necessary for a causal square-root stream.
// A series starting at x^(2k), k>0, would require k future coefficients.
class OnlineSqrt {
    OnlineSquare square;
    mint scale,prev;
    usize count=0;
    bool negative;
public:
    explicit OnlineSqrt(bool other_root=false) : negative(other_root) {}
    mint push(mint x) {
        if (!count) {
            if (x==0) throw std::invalid_argument("square root needs nonzero constant");
            auto r=modular_sqrt_prime(x.val(),ntt998::mod);
            if (!r) throw std::domain_error("no square root of constant");
            prev=negative ? -mint(*r) : mint(*r);
            scale=(prev*2).inv();
            count=1;
            return prev;
        }
        mint rest=count==1 ? mint(0) : square.push(prev);
        ++count;
        return prev=(x-rest)*scale;
    }
};

// Track both outputs. The derivatives have a common input f' and use
// only previously emitted coefficients of sin(f) and cos(f).
class OnlineSinCos {
    OnlineProduct a{0,ntt998::convolution},b{0,ntt998::convolution};
    online_detail::IndexInverses indices;
    mint s=0,c=1;
    bool first=true;
public:
    std::pair<mint,mint> push(mint x) {
        if (first) {
            if (x!=0) throw std::invalid_argument("sine needs zero constant");
            first=false;
            return {s,c};
        }
        auto [t,inv]=indices.next();
        const mint ds=a.push(t*x,c),dc=-b.push(t*x,s);
        s=ds*inv;
        c=dc*inv;
        return {s,c};
    }
};
} // namespace eez::daily::fps998
