#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/OnlineWeightedCovariance.hpp
// https://28q.github.io/eezCPLibrary/daily/math/OnlineWeightedCovariance.hpp.html
#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>
#include <stdexcept>

namespace eez::daily {

class OnlineWeightedCovariance {
    using R=long double;

public:
    struct Moments { R variance_x,variance_y,covariance; };

private:
    R weight_=0,x_=0,y_=0,bias_=0;
    Moments m_{0,0,0};

    static R scaled_difference(R a,R b,R scale) {
        const R d=a-b;
        return std::isfinite(d)?d*scale:a*scale-b*scale;
    }
    static bool finite(Moments m) {
        return std::isfinite(m.variance_x)&&std::isfinite(m.variance_y)&&std::isfinite(m.covariance);
    }

public:
    R total_weight() const noexcept { return weight_; }

    std::optional<std::pair<R,R>> mean() const {
        if (!weight_) return std::nullopt;
        return std::pair{x_,y_};
    }

    std::optional<Moments> population() const {
        if (!weight_) return std::nullopt;
        return m_;
    }

    // Reliability-weight estimate: divide central sums by W-sum(w_i^2)/W.
    std::optional<Moments> reliability_unbiased() const {
        if (!(bias_>0)) return std::nullopt;
        const Moments out{m_.variance_x/bias_,m_.variance_y/bias_,m_.covariance/bias_};
        if (!finite(out)) throw std::overflow_error("unbiased covariance overflow");
        return out;
    }

    std::optional<R> correlation() const {
        if (!(m_.variance_x>0&&m_.variance_y>0)) return std::nullopt;
        return std::clamp((m_.covariance/std::sqrt(m_.variance_x))/std::sqrt(m_.variance_y),-1.L,1.L);
    }

    void add(R x,R y,R weight=1) {
        if (!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(weight)||!(weight>=0))
            throw std::invalid_argument("invalid weighted observation");
        OnlineWeightedCovariance point;
        point.weight_=weight;
        point.x_=x;
        point.y_=y;
        merge(point);
    }

    void merge(const OnlineWeightedCovariance& other) {
        if (!other.weight_) return;
        if (!weight_) { *this=other; return; }
        const R total=weight_+other.weight_;
        if (!std::isfinite(total)) throw std::overflow_error("covariance weight sum overflow");
        const R a=weight_/total,b=other.weight_/total;
        const R scale=std::sqrt(a)*std::sqrt(b);
        const R dx=scaled_difference(other.x_,x_,scale),dy=scaled_difference(other.y_,y_,scale);
        const Moments m{a*m_.variance_x+b*other.m_.variance_x+dx*dx,
                        a*m_.variance_y+b*other.m_.variance_y+dy*dy,
                        a*m_.covariance+b*other.m_.covariance+dx*dy};
        if (!finite(m)) throw std::overflow_error("covariance moments overflow");
        // Interpolate from the heavier sample to preserve small interpolation parameters.
        const R x=a>=b?std::lerp(x_,other.x_,b):std::lerp(other.x_,x_,a);
        const R y=a>=b?std::lerp(y_,other.y_,b):std::lerp(other.y_,y_,a);
        const R bias=a*a*bias_+b*b*other.bias_+2*(a*b);
        weight_=total;
        x_=x;
        y_=y;
        bias_=bias;
        m_=m;
    }
};

} // namespace eez::daily
