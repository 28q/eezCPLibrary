#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/CompositionPlan.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html
#include <algorithm>
#include <bit>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

namespace composition_detail {
template<class F,class Conv>
std::vector<F> product(Conv& conv,const std::vector<F>& a,const std::vector<F>& b) {
    auto p = conv(a,b);
    if (p.size() != a.size()+b.size()-1)
        throw std::invalid_argument("CompositionPlan product length");
    return p;
}
} // namespace composition_detail

// Composition with a fixed inner g, and its exact transpose. The ring may
// have positive characteristic or zero divisors. g(0) must be zero.
template<class F,class Conv>
class CompositionPlan {
    static_assert(!std::is_same_v<F,bool>, "use a ring type");
    using Vec = std::vector<F>;
    Conv conv_;
    int n_, N_;
    // At height h, store Q = 1 + y*q with deg_x q < h and deg_y q < N/h.
    // The coefficient of x^i y^j in q lives at j*h+i.
    std::vector<Vec> levels_;

    Vec product(const Vec& a,const Vec& b) {
        return composition_detail::product(conv_,a,b);
    }
    // Split f(x,y) = e(x^2,y) + x*o(x^2,y). The y stride h prevents
    // interference between coefficient rows in all products below.
    Vec parity(const Vec& f,int h,int bit) const {
        Vec a(N_-h/2,F(0));
        for (int b=0; b<N_; b+=h)
            for (int j=0; j<h/2; ++j) a[b+j] = f[b+2*j+bit];
        return a;
    }
    Vec reduce(const Vec& q,int h) {
        Vec e = parity(q,h,0), o = parity(q,h,1);
        Vec a = product(e,e), b = product(o,o);
        Vec z(N_,F(0));
        // (Q(x)Q(-x)-1)/y = 2e + y(e^2-x^2 o^2).
        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {
            if (2*i<N_) z[i+j] = e[2*i+j]+e[2*i+j];
            if (i) {
                int t = 2*i-h+j;
                z[i+j] = z[i+j]+a[t];
                if (j) z[i+j] = z[i+j]-b[t-1];
            }
        }
        return z;
    }
    Vec descend(const Vec& p,const Vec& q,int h) {
        auto pe = parity(p,h,0), po = parity(p,h,1);
        auto a = product(po,parity(q,h,0));
        auto b = product(pe,parity(q,h,1));
        Vec z(N_,F(0));
        // The odd part of P(x)Q(-x) is po + y(po*e - pe*o).
        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {
            if (2*i<N_) z[i+j] = po[2*i+j];
            if (i) {
                int t = 2*i-h+j;
                z[i+j] = z[i+j]+a[t]-b[t];
            }
        }
        return z;
    }
    Vec ascend(const Vec& w,const Vec& q,int h) {
        // Transpose the product part: drop y^0, reverse the remaining
        // weights in both coordinates and convolve with the same kernels.
        Vec rev(2*N_-h-h/2,F(0));
        for (int i=h/2; i<N_; i+=h/2)
            for (int j=0; j<h/2; ++j) rev[2*N_-2*i-h/2-1-j] = w[i+j];
        auto a = product(rev,parity(q,h,0));
        auto b = product(rev,parity(q,h,1));
        Vec z(N_,F(0));
        for (int i=0; i<N_; i+=h) for (int j=0; j<h/2; ++j) {
            int t = 2*N_-h-h/2-1-i-j;
            z[i+2*j] = F(0)-b[t];
            z[i+2*j+1] = w[i/2+j]+a[t];
        }
        return z;
    }

public:
    CompositionPlan(const Vec& inner, Conv convolution) : conv_(std::move(convolution)) {
        if (inner.size()>INT_MAX/8) throw std::length_error("CompositionPlan size");
        n_ = int(inner.size());
        N_ = int(std::bit_ceil(unsigned(n_)));
        if (n_ && !(inner[0] == F(0))) throw std::invalid_argument("CompositionPlan constant");
        if (N_ == 1) return;
        Vec q(N_,F(0));
        for (int i=0; i<n_; ++i) q[i] = F(0)-inner[i];
        levels_.push_back(std::move(q));
        for (int h=N_; h>2; h/=2) levels_.push_back(reduce(levels_.back(),h));
    }
    int size() const { return n_; }

    // Output k is the dot product of weight with g^k mod x^n.
    Vec project(const Vec& weight) {
        if (weight.size()!=std::size_t(n_)) throw std::invalid_argument("CompositionPlan weight");
        Vec p(N_,F(0));
        std::reverse_copy(weight.begin(),weight.end(),p.end()-n_);
        int h = N_;
        for (const auto& q : levels_) {
            p = descend(p,q,h);
            h /= 2;
        }
        return Vec(p.begin(),p.begin()+n_);
    }
    Vec compose(const Vec& outer) {
        if (outer.size()!=std::size_t(n_)) throw std::invalid_argument("CompositionPlan outer");
        auto w = outer;
        w.resize(N_,F(0));
        int h = 1;
        for (auto it=levels_.rbegin(); it!=levels_.rend(); ++it) {
            h *= 2;
            w = ascend(w,*it,h);
        }
        return Vec(w.rbegin(),w.rbegin()+n_);
    }
};

template<class F,class Conv>
CompositionPlan(const std::vector<F>&,Conv) -> CompositionPlan<F,Conv>;

// The caller supplies the inverse of f[1]. No division by a coefficient
// index, and no restriction on the characteristic, is needed.
template<class F,class Conv>
std::vector<F> revert_series(const std::vector<F>& f, F inverse_linear, Conv convolution) {
    using Vec = std::vector<F>;
    if (f.size()<2 || !(f[0] == F(0)) || !(f[1]*inverse_linear == F(1)))
        throw std::invalid_argument("revert_series linear term");
    if (f.size()>INT_MAX/8) throw std::length_error("revert_series size");
    int n = int(f.size());
    Vec g{F(0),inverse_linear};
    for (int m=2; m<n; m*=2) {
        int t = std::min(2*m,n);
        g.resize(t,F(0));
        Vec h = CompositionPlan(g,convolution).compose(Vec(f.begin(),f.begin()+t));
        // H = f(g)-x = lambda*x^m + ... . By the chain rule, modulo x^m,
        // 1/f'(g) = g'*(1-m*lambda*x^(m-1)). Keep that last correction.
        Vec dg;
        dg.reserve(m-1);
        for (int i=1; i<m; ++i) dg.push_back(g[i]*F(i));
        Vec d = composition_detail::product(convolution,Vec(h.begin()+m,h.end()),dg);
        for (int i=m; i<t && i-m<int(d.size()); ++i) g[i] = F(0)-d[i-m];
        if (t == 2*m) g[t-1] = g[t-1]+F(m)*h[m]*h[m]*g[1];
    }
    return g;
}

} // namespace eez::fast
