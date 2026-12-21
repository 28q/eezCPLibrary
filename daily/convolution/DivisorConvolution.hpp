#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/DivisorConvolution.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/DivisorConvolution.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>
#include "../math/Factor64.hpp"

namespace eez::daily {
enum class DivisorFold { gcd, lcm };

// gcd uses upper (multiple) sums; lcm uses lower (divisor) sums.
template<bool Inverse=false,class T>
void divisor_transform(std::vector<T>& a,DivisorFold kind) {
    using S=std::size_t;
    const S n=a.size();
    std::vector<bool> composite(n);
    for (S p=2;p && p<=n;++p) if(!composite[p-1]) {
        if(p<=n/p) for(S i=p*p;;i+=p) {
            composite[i-1]=true;
            if(n-i<p) break;
        }
        const bool lower=kind==DivisorFold::lcm;
        const auto step=[&](S i) {
            const S x=lower?i*p-1:i-1,y=lower?i-1:i*p-1;
            if constexpr(Inverse) a[x]=a[x]-a[y];
            else a[x]=a[x]+a[y];
        };
        if(lower!=Inverse) for(S i=1;i<=n/p;++i) step(i);
        else for(S i=n/p;i>0;--i) step(i);
    }
}

template<class T>
std::vector<T> divisor_convolution(std::vector<T> a,std::vector<T> b,DivisorFold kind) {
    if(a.size()!=b.size()) throw std::invalid_argument("unequal dense divisor widths");
    divisor_transform(a,kind);
    divisor_transform(b,kind);
    for(std::size_t i=0;i<a.size();++i) a[i]=a[i]*b[i];
    divisor_transform<true>(a,kind);
    return a;
}

class DivisorLattice {
    using U=std::uint64_t;
    using S=std::size_t;
    struct Axis {U prime; S stride,radix;};
    U modulus_;
    std::vector<Axis> axes_;
    std::vector<U> divisors_;
public:
    explicit DivisorLattice(U modulus,S max_entries=1'000'000):modulus_(modulus) {
        if(!modulus) throw std::invalid_argument("zero divisor modulus");
        if(!max_entries) throw std::length_error("divisor lattice budget exceeded");
        const auto factors=factorize_64(modulus);
        S size=1;
        for(S i=0;i<factors.size();) {
            const U p=factors[i];
            S radix=1;
            do { ++radix; } while(++i<factors.size() && factors[i]==p);
            if(size>max_entries/radix || size>divisors_.max_size()/radix)
                throw std::length_error("divisor lattice budget exceeded");
            axes_.push_back({p,size,radix});
            size*=radix;
        }
        divisors_.reserve(size);
        divisors_.push_back(1);
        for(auto [p,s,r]:axes_)
            for(S i=s;i<s*r;++i) divisors_.push_back(divisors_[i-s]*p);
    }
    std::span<const U> divisors() const { return divisors_; }
    S index(U d) const {
        if(!d || modulus_%d) throw std::out_of_range("not a divisor of the modulus");
        S id=0;
        for(auto [p,s,r]:axes_) {
            while(d%p==0) {d/=p;id+=s;}
        }
        return id;
    }
    template<bool Inverse=false,class T>
    void transform(std::vector<T>& a,DivisorFold kind) const {
        if(a.size()!=divisors_.size()) throw std::invalid_argument("wrong divisor lattice width");
        for(auto [p,s,r]:axes_) {
            const bool lower=kind==DivisorFold::lcm;
            for(S base=0;base<a.size();base+=s*r) for(S j=0;j<s;++j) {
                const auto step=[&](S k) {
                    const S l=base+j+k*s,h=l+s;
                    const S x=lower?h:l,y=lower?l:h;
                    if constexpr(Inverse) a[x]=a[x]-a[y];
                    else a[x]=a[x]+a[y];
                };
                if(lower!=Inverse) for(S k=0;k+1<r;++k) step(k);
                else for(S k=r-1;k>0;--k) step(k-1);
            }
        }
    }
    template<class T>
    std::vector<T> convolution(std::vector<T> a,std::vector<T> b,DivisorFold kind) const {
        transform(a,kind);
        transform(b,kind);
        for(S i=0;i<a.size();++i) a[i]=a[i]*b[i];
        transform<true>(a,kind);
        return a;
    }
};
} // namespace eez::daily
