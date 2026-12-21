#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLegendreQuadrature.hpp
// https://28q.github.io/eezCPLibrary/daily/math/GaussLegendreQuadrature.hpp.html
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class GaussLegendreQuadrature {
    std::vector<std::pair<long double,long double>> points_;

public:
    // Ordered (node, weight) pairs for the interval [-1,1].
    explicit GaussLegendreQuadrature(std::size_t order) {
        if (order==0 || order>512) throw std::invalid_argument("quadrature order");
        points_.resize(order);
        auto eval=[&](long double x) {
            long double prev=1, curr=x;
            for (std::size_t k=2;k<=order;++k) {
                const auto next=((2*k-1)*x*curr-(k-1)*prev)/k;
                prev=curr;
                curr=next;
            }
            return std::pair{curr,order*(prev-x*curr)/(1-x*x)};
        };
        for (std::size_t i=0;i<(order+1)/2;++i) {
            const bool center=i==order-1-i;
            auto x=center?0.L:std::cos(std::numbers::pi_v<long double>*(i+0.75L)/(order+0.5L));
            if (!center) {
                bool stable=false;
                for (int iter=0;iter<64;++iter) {
                    const auto [p,dp]=eval(x);
                    const auto d=p/dp;
                    x-=d;
                    if (std::abs(d)<=4*std::numeric_limits<long double>::epsilon()) {
                        stable=true;
                        break;
                    }
                }
                if (!stable || !(x>0 && x<1)) throw std::runtime_error("quadrature root");
            }
            const auto d=eval(x).second;
            const auto w=2/((1-x*x)*d*d);
            points_[i]={-x,w};
            points_[order-1-i]={x,w};
        }
    }

    const auto& points() const noexcept { return points_; }

    template<class Function>
    long double integrate(long double a,long double b,Function&& f) const {
        if (!std::isfinite(a) || !std::isfinite(b)) throw std::invalid_argument("quadrature interval");
        if (a==b) return 0;
        const auto half=std::midpoint(-a,b);
        long double sum=0, correction=0;
        for (const auto& [x,w]:points_) {
            // lerp avoids forming b-a and keeps the transformed node between a and b.
            const auto term=w*f(std::lerp(a,b,(x+1)/2))-correction;
            const auto next=sum+term;
            correction=(next-sum)-term;
            sum=next;
        }
        return half*sum;
    }
};

} // namespace eez::daily
