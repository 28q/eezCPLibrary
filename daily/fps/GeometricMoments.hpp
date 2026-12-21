#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/GeometricMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/GeometricMoments.hpp.html
#include "CountingSeries.hpp"

namespace eez::daily::fps998 {
namespace moments_detail {
inline Series exponential(mint a,usize n) {
    if (!n) return {};
    return counting_detail::factorial(n-1,true).scale(a);
}
// Apply sum kernel[i] D^i to a polynomial with D=d/dx.
inline Series differential(const Series& f,const Series& kernel) {
    const usize n=f.size();
    return to_egf(from_egf(f).rev().mul(kernel,n).rev());
}
inline Series geometric_egf(std::uint64_t count,usize n,mint r,mint step) {
    if (!n || !count) return Series(n);
    if (step==0) {
        mint total=r==1 ? mint(count) : (1-r.pow(count))*(1-r).inv();
        return Series{total}.pre(n);
    }
    // Sum r^i exp(i*step*x). When r=1 both numerator and denominator
    // have zero constant term; cancel x before dividing.
    const usize shift=r==1;
    auto p=Series{1}-exponential(step*mint(count),n+shift)*r.pow(count);
    auto q=Series{1}-exponential(step,n+shift)*r;
    return (p>>shift).div(q>>shift,n);
}
} // namespace moments_detail

// All moments sum_{i=0}^{count-1} ratio^i (first+i*step)^k for k=0..degree.
inline Series geometric_moments(std::uint64_t count,usize degree,mint ratio=1,
                                mint first=0,mint step=1) {
    if (degree>=ntt998::max_size/2-1) throw std::length_error("moment degree");
    usize n=degree+1;
    auto egf=moments_detail::geometric_egf(count,n,ratio,step);
    if (first!=0) egf=egf.mul(moments_detail::exponential(first,n),n);
    return from_egf(std::move(egf));
}

// The complete polynomial sum_i ratio^i f(x+i*step).
inline Series sum_translates(const Series& f,std::uint64_t count,mint ratio=1,mint step=1) {
    const auto kernel=moments_detail::geometric_egf(count,f.size(),ratio,step);
    return moments_detail::differential(f,kernel);
}

// Solve ratio*g(x+step)-g(x)=f(x), choosing g(0)=0 if ratio=1.
// The shift operator exp(step*D) makes the inverse a differential series.
inline Series antidifference(const Series& f,mint step=1,mint ratio=1) {
    const usize drop=ratio==1;
    if (drop && step==0) throw std::invalid_argument("zero difference operator");
    auto symbol=moments_detail::exponential(step,f.size()+drop)*ratio-Series{1};
    auto p=moments_detail::differential(f,(symbol>>drop).inv(f.size()));
    return drop ? p.integral() : p;
}

// Preprocessing O(M(d)), two evaluations per range, including huge indices.
class GeometricPolynomialSum {
    Series g;
    mint ratio,first,step;
    mint endpoint(std::uint64_t i) const { return ratio.pow(i)*g.eval(first+mint(i)*step); }
public:
    explicit GeometricPolynomialSum(const Series& f,mint ratio_=1,mint first_=0,mint step_=1)
        : ratio(ratio_),first(first_),step(step_) {
        if (step==0) {
            g=antidifference({f.eval(first)},1,ratio);
            first=0;
            step=1;
        } else g=antidifference(f,step,ratio);
    }
    mint sum(std::uint64_t l,std::uint64_t r) const {
        if (r<l) throw std::invalid_argument("reversed range");
        return endpoint(r)-endpoint(l);
    }
    mint prefix(std::uint64_t n) const { return sum(0,n); }
};
} // namespace eez::daily::fps998
