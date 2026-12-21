#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChebyshevSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ChebyshevSeries.hpp.html
#include <cmath>
#include <cstddef>
#include <numbers>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ChebyshevSeries {
    long double a_,b_,half_;
    std::vector<long double> c_;

public:
    // Coefficients of sum_k c[k] T_k(t), with t linearly mapped from [a,b] to [-1,1].
    ChebyshevSeries(long double a,long double b,std::vector<long double> coefficients):
        a_(a),b_(b),half_(std::midpoint(-a,b)),c_(std::move(coefficients)) {
        if (!std::isfinite(a)||!std::isfinite(b)||!(a<b)||!(half_>0))
            throw std::invalid_argument("invalid Chebyshev interval");
        for (const auto c:c_)
            if (!std::isfinite(c)) throw std::invalid_argument("invalid Chebyshev coefficient");
    }

    const auto& coefficients() const noexcept { return c_; }

    template<class F>
    static ChebyshevSeries interpolate(long double a,long double b,std::size_t n,F&& f) {
        ChebyshevSeries out(a,b,{});
        if (!n) throw std::invalid_argument("need Chebyshev nodes");
        out.c_.resize(n);
        for (std::size_t j=0;j<n;++j) {
            const auto theta=std::numbers::pi_v<long double>*(static_cast<long double>(j)+0.5L)/n;
            const auto t=std::cos(theta);
            const auto v=f(std::lerp(a,b,(1+t)/2));
            if (!std::isfinite(v)) throw std::invalid_argument("invalid Chebyshev sample");
            out.c_[0]+=v/n;
            // Sample tracks cos(k theta) by the Chebyshev recurrence.
            long double prev=1,curr=t;
            for (std::size_t k=1;k<n;++k) {
                out.c_[k]+=(v/n)*2*curr;
                const auto next=2*t*curr-prev;
                prev=curr;
                curr=next;
            }
        }
        for (const auto c:out.c_)
            if (!std::isfinite(c)) throw std::overflow_error("Chebyshev coefficient overflow");
        return out;
    }

    long double evaluate(long double x) const {
        if (!(x>=a_&&x<=b_)) throw std::out_of_range("Chebyshev evaluation outside interval");
        if (c_.empty()) return 0;
        const auto t=x==a_?-1.L:x==b_?1.L:(x-std::midpoint(a_,b_))/half_;
        long double next=0,next2=0;
        for (std::size_t i=c_.size();i-->1;) {
            const auto value=c_[i]+2*t*next-next2;
            next2=next;
            next=value;
        }
        return c_[0]+t*next-next2;
    }

    ChebyshevSeries derivative() const {
        if (c_.size()<=1) return {a_,b_,{}};
        std::vector<long double> d(c_.size()-1);
        long double next=0,next2=0;
        for (std::size_t k=c_.size();k-->1;) {
            d[k-1]=next2+2*static_cast<long double>(k)*c_[k];
            next2=next;
            next=d[k-1];
        }
        d[0]*=0.5L;
        for (auto& v:d) v/=half_;
        return {a_,b_,std::move(d)};
    }
};

} // namespace eez::daily
