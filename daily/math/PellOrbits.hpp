#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PellOrbits.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PellOrbits.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The order Z[sqrt(D)], not necessarily the maximal quadratic order.
template<class Int>
class PellOrbits {
public:
    struct Pair { Int x,y; };
private:
    using U=std::uint64_t;
    U d_;
    Pair epsilon_{1,0};
    std::optional<Pair> negative_;

    static U sqrt_word(U d){
        U l=0,r=U(1)<<32;
        while(r-l>1){
            const U m=l+(r-l)/2;
            if(m<=d/m)l=m;else r=m;
        }
        return l;
    }
    static Int sqrt_int(const Int& z){
        if(z<=1)return z;
        std::size_t l=0,r=1;
        while((z>>r)!=0){
            if(r>std::numeric_limits<std::size_t>::max()/2)
                throw std::length_error("Pell square-root bit length");
            r*=2;
        }
        while(r-l>1){
            const auto m=l+(r-l)/2;
            if((z>>m)==0)r=m;else l=m;
        }
        Int s=Int(1)<<(r/2+r%2);
        for(;;){
            Int t=(s+z/s)/2;
            if(t>=s)return s;
            s=std::move(t);
        }
    }
    static int cmp_zero(const Int& a){return (a>0)-(a<0);}

public:
    explicit PellOrbits(U d,std::size_t period_budget=100'000,std::size_t unit_bits=65'536):d_(d) {
        const U a0=sqrt_word(d);
        if(a0*a0==d)throw std::invalid_argument("Pell radicand must be positive and nonsquare");
        if(!unit_bits || !period_budget)throw std::length_error("Pell unit budget exhausted");
        const Int limit=Int(1)<<unit_bits;
        U m=0,den=1,a=a0;
        Pair p{0,1},q{1,0};
        for(std::size_t i=0;i<period_budget;++i){
            Pair next{a*q.x+p.x,a*q.y+p.y};
            if(next.x>=limit || next.y>=limit)throw std::length_error("Pell unit bit budget exceeded");
            p=std::move(q);q=std::move(next);
            // m' is at most floor(sqrt(D)); widen the transient product.
            m=U(__uint128_t(den)*a-m);
            den=(d_-m*m)/den;
            a=(a0+m)/den;
            if(a==2*a0){
                if((i&1)==0){
                    epsilon_=multiply(q,q);
                    if(epsilon_.x>=limit || epsilon_.y>=limit)
                        throw std::length_error("Pell unit bit budget exceeded");
                    negative_=std::move(q);
                }else epsilon_=std::move(q);
                return;
            }
        }
        throw std::length_error("Pell continued fraction period budget exceeded");
    }

    U radicand() const {return d_;}
    const Pair& positive_unit() const {return epsilon_;}
    const std::optional<Pair>& negative_unit() const {return negative_;}
    Pair conjugate(const Pair& a) const {return {a.x,-a.y};}
    Pair multiply(const Pair& a,const Pair& b) const {
        return {a.x*b.x+(a.y*b.y)*d_,a.x*b.y+a.y*b.x};
    }
    Int norm(const Pair& a) const {return a.x*a.x-(a.y*a.y)*d_;}
    int sign(const Pair& a) const {
        const int x=cmp_zero(a.x),y=cmp_zero(a.y);
        if(!x)return y;
        if(!y || x==y)return x;
        return x*cmp_zero(norm(a));
    }

    // One positive embedding per orbit under multiplication by epsilon^k, k in Z.
    std::vector<Pair> representatives(const Int& n,U trial_budget) const {
        if(n==0)return {{0,0}};
        const Int q=n<0?-n:n;
        if(!trial_budget)throw std::length_error("Pell orbit trial budget exceeded");
        const Int cap=(trial_budget-1)/2+1, radius2=2*q*epsilon_.x;
        if(radius2>=cap*cap*d_)throw std::length_error("Pell orbit trial budget exceeded");
        const Int limit=sqrt_int(radius2/d_);
        const Pair upper=multiply(epsilon_,epsilon_);
        const auto in_band=[&](const Pair& a){
            if(sign(a)<=0)return false;
            const Pair z=multiply(epsilon_,multiply(a,a));
            return sign({z.x-q,z.y})>=0 && sign({z.x-q*upper.x,z.y-q*upper.y})<0;
        };
        std::vector<Pair> out;
        for(Int y=-limit;y<=limit;++y){
            const Int square=n+(y*y)*d_;
            if(square<0)continue;
            const Int x=sqrt_int(square);
            if(x*x!=square)continue;
            if(in_band({x,y}))out.push_back({x,y});
            if(x!=0 && in_band({-x,y}))out.push_back({-x,y});
        }
        return out;
    }
};
} // namespace eez::daily
