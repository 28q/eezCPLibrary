#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSurdFloorMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html
// Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer storage.

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>

namespace eez::daily {

template<class Int>
class QuadraticSurdFloorMoments {
public:
    struct Surd { Int a,b,c; };
    struct Result { Int sum,index_weighted,binomial,squares; };

    explicit QuadraticSurdFloorMoments(Int radicand) : d_(std::move(radicand)), root_(0) {
        if (d_<0) throw std::invalid_argument("negative quadratic radicand");
        root_=isqrt(d_);
        rational_=root_*root_==d_;
    }

    [[nodiscard]] Int floor(const Surd& x) const { return floor_normal(input(x)); }

    [[nodiscard]] Result moments(std::uint64_t n,const Surd& alpha,const Surd& beta) const {
        const Surd a=input(alpha), b=input(beta);
        const Three t=recurse(n,a,b);
        return {t.sum,t.weighted,t.binomial,2*t.binomial+t.sum};
    }

private:
    struct Three { Int sum,weighted,binomial; };
    Int d_,root_;
    bool rational_;

    static Int gcd(Int a,Int b) {
        if (a<0) a=-a;
        if (b<0) b=-b;
        while (b!=0) {
            Int r=a%b;
            a=std::move(b);
            b=std::move(r);
        }
        return a;
    }

    static Int isqrt(const Int& x) {
        if (x<2) return x;
        // Locate the bit length with logarithmically many exact shifts.
        std::size_t lo=0,hi=1;
        while ((x>>hi)!=0) {
            if (hi>std::numeric_limits<std::size_t>::max()/2)
                throw std::length_error("quadratic integer bit length");
            hi*=2;
        }
        while (hi-lo>1) {
            const auto m=lo+(hi-lo)/2;
            if ((x>>m)!=0) lo=m;
            else hi=m;
        }
        Int r=Int(1)<<((hi/2)+(hi%2));
        for (;;) {
            Int s=(r+x/r)/2;
            if (s>=r) return r;
            r=std::move(s);
        }
    }

    Surd input(Surd x) const {
        if (x.c<=0) throw std::invalid_argument("nonpositive quadratic denominator");
        if (rational_) {
            x.a+=x.b*root_;
            x.b=0;
        }
        return reduce(std::move(x));
    }

    static Surd reduce(Surd x) {
        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c; }
        const Int div=gcd(gcd(x.a,x.b),x.c);
        x.a/=div;
        x.b/=div;
        x.c/=div;
        return x;
    }

    Int floor_normal(const Surd& x) const {
        Int a=x.a;
        if (x.b!=0) {
            const Int rad=x.b*x.b*d_, r=isqrt(rad);
            if (x.b>0) a+=r;
            else {
                a-=r;
                if (r*r!=rad) --a;
            }
        }
        Int q=a/x.c;
        if (a%x.c<0) --q;
        return q;
    }

    Surd inverse(const Surd& x) const {
        if (x.b==0) return reduce({x.c,0,x.a});
        return reduce({x.c*x.a,-x.c*x.b,x.a*x.a-d_*x.b*x.b});
    }

    Surd product(const Surd& x,const Surd& y) const {
        return reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});
    }

    static Int choose2(const Int& x) { return x*(x-1)/2; }

    Three recurse(std::uint64_t n,Surd a,Surd b) const {
        if (!n) return {0,0,0};
        const Int A=floor_normal(a), B=floor_normal(b);
        a.a-=A*a.c;
        b.a-=B*b.c;
        const Int nn=n, last=n-1;
        const Int H=floor_normal({a.a*last*b.c+b.a*a.c,a.b*last*b.c+b.b*a.c,a.c*b.c});
        const Int n2=choose2(nn);
        Three y{0,0,0};
        if (H!=0) {
            // z_j is the negative first index reaching layer H-j.
            const Surd inv=inverse(a);
            b.a-=H*b.c;
            const Three z=recurse(static_cast<std::uint64_t>(H),inv,product(b,inv));
            y={nn*H+z.sum,H*n2-z.binomial-z.sum,nn*choose2(H)+(H-1)*z.sum-z.weighted};
        }
        if (A==0 && B==0) return y;
        const Int n3=n2*(nn-2)/3;
        return {
            y.sum+A*n2+B*nn,
            y.weighted+A*(2*n3+n2)+B*n2,
            y.binomial+A*y.weighted+B*y.sum+A*A*n3+(choose2(A)+A*B)*n2+nn*choose2(B)
        };
    }
};

} // namespace eez::daily
