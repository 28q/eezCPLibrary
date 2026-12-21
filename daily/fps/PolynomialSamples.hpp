#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialSamples.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialSamples.hpp.html
#include "ConsecutiveSampleShift.hpp"
#include "CountingSeries.hpp"
#include "GeometricPolynomial.hpp"
#include "PolynomialTools.hpp"
#include "../math/LagrangeInterpolation.hpp"

namespace eez::daily::fps998 {

// y[i] = f(i), deg f < y.size(). An empty table represents f=0.
inline Series shift_samples(const Series& y,mint start,usize count) {
    return consecutive_sample_shift<mint>(y,start,count,0,1,ntt998::convolution,
                                           [](mint v){ return v.inv(); });
}
// Here f is a polynomial in the ordinary monomial basis.
inline Series evaluate_geometric(const Series& f,mint first,mint ratio,usize count) {
    return geometric_evaluate<mint>(f,first,ratio,count,0,1,ntt998::convolution,
                                    [](mint v){ return std::optional{v.inv()}; });
}
inline Series interpolate_geometric(const Series& y,mint first,mint ratio) {
    return geometric_interpolate<mint>(y,first,ratio,0,1,ntt998::convolution,
                                       [](mint v){ return std::optional{v.inv()}; });
}

// Coefficients in the basis binom(x,k), i.e. forward differences at 0.
inline Series forward_differences(const Series& y) {
    if (y.empty()) return {};
    auto b=counting_detail::factorial(y.size()-1,true).scale(-1);
    return from_egf(to_egf(y).mul(b,y.size()));
}
inline Series from_differences(const Series& delta,usize count) {
    if (!count) return {};
    auto b=counting_detail::factorial(count-1,true);
    return from_egf(to_egf(delta.pre(std::min(count,delta.size()))).mul(b,count));
}

inline Fraction sample_generating_function(const Series& y) {
    const auto n=y.size();
    if (n>=ntt998::max_size/2) throw std::length_error("sample series length");
    auto q=Series{1,-1}.pow(n,n+1);
    return {y.mul(q,n),std::move(q)};
}

// Samples of h(t)=sum_{i=0}^t f(i) g(t-i). Its degree is < |a|+|b|.
inline Series convolve_samples(const Series& a,const Series& b) {
    if (a.empty() || b.empty()) return {};
    const usize n=a.size()+b.size();
    auto x=a,y=b;
    auto u=shift_samples(a,a.size(),b.size());
    auto v=shift_samples(b,b.size(),a.size());
    x.insert(x.end(),u.begin(),u.end());
    y.insert(y.end(),v.begin(),v.end());
    return x.mul(y,n);
}

class SampleSum {
    Series q;
    mint r;
    mint endpoint(std::uint64_t k) const {
        return r.pow(k)*lagrange_consecutive(q,mint(k));
    }
public:
    explicit SampleSum(const Series& y,mint ratio=1) : r(ratio) {
        const usize n=y.size();
        if (!n) return;
        if (n>=ntt998::max_size/2) throw std::length_error("sample sum length");
        if (r==0) { q={-y[0]}; return; }
        q.resize(n+1);
        mint p=1;
        for (usize i=0; i<n; ++i) {
            q[i+1]=q[i]+p*y[i];
            p*=r;
        }
        if (r==1) return;
        // S(i)=r^i Q(i)-Q(0), deg Q<n. Enforcing Delta^n Q(0)=0
        // gives sum binom(n,i)(-r)^(n-i) (S(i)+Q(0)) = 0.
        auto b=counting_detail::factorial(n,true);
        mint sum=0,weight=0,t=1;
        for (usize i=0; i<=n; ++i) {
            const auto c=t*b[i]*b[n-i];
            sum+=c*q[n-i];
            weight+=c;
            t*=-r;
        }
        mint offset=-sum*weight.inv(),inv=r.inv();
        q.resize(n);
        p=1;
        for (auto& x:q) { x=(x+offset)*p; p*=inv; }
    }
    mint sum(std::uint64_t l,std::uint64_t end) const {
        if (l>end) throw std::invalid_argument("reversed range");
        return endpoint(end)-endpoint(l);
    }
    mint prefix(std::uint64_t n) const { return sum(0,n); }
    Series prefixes(std::uint64_t start,usize count) const {
        auto v=shift_samples(q,mint(start),count);
        auto p=r.pow(start);
        for (auto& x:v) { x=x*p-q.coeff(0); p*=r; }
        return v;
    }
};
} // namespace eez::daily::fps998
