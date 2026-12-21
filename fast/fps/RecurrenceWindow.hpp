#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/RecurrenceWindow.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html
#include <algorithm>
#include <bit>
#include <climits>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Reuse a fixed linear recurrence and window for many initial vectors,
// or obtain a linear statistic of that window in the initial basis.
// The caller provides a cyclic transform and its normalized inverse.
template<class F, class Transform>
class RecurrenceWindow {
    using Vec = std::vector<F>;
    int d_, m_;
    Transform transform_;
    Vec q_, window_;

    void run(Vec& v, bool inverse) {
        auto n = v.size();
        transform_(v,inverse);
        if (v.size() != n) throw std::invalid_argument("transform resized vector");
    }
    static int length(int n) { return int(std::bit_ceil(unsigned(n))); }

    // Take coefficients [l,l+n) by cyclic convolution; higher folded
    // coefficients, if any, land strictly below l.
    Vec middle(Vec a, Vec b, int l, int n) {
        int len = length(std::max({l+n,int(a.size()),int(b.size()),int(a.size()+b.size())-1-l}));
        a.resize(len,F(0)); b.resize(len,F(0));
        run(a,false);
        run(b,false);
        for (int j = 0; j < len; ++j) a[j] = a[j]*b[j];
        run(a,true);
        return Vec(a.begin()+l,a.begin()+l+n);
    }
    Vec reciprocal(const Vec& q,int n) {
        Vec z{F(1)};
        while (int(z.size()) < n) {
            int h = int(z.size()), extra = std::min(h,n-h);
            Vec p(q.begin(),q.begin()+std::min(h+extra,int(q.size())));
            Vec error = middle(std::move(p),z,h,extra);
            Vec tail = middle(Vec(z.begin(),z.begin()+extra),std::move(error),0,extra);
            for (const auto& e : tail) z.push_back(F(0)-e);
        }
        return z;
    }

    // Return cnt terms of 1/q starting at lo, with coefficients of
    // negative degree defined to be zero. No computation of lo+cnt.
    Vec extract(const Vec& q,__int128_t lo,int cnt) {
        if (lo <= 0) {
            int pad = int(-lo);
            auto z = reciprocal(q,cnt-pad);
            z.insert(z.begin(),pad,F(0));
            return z;
        }
        // 1/Q(x) = Q(-x) / R(x^2), R(x^2) = Q(x)Q(-x).
        const auto sub = lo > d_ ? (lo-d_+1)/2 : 0;
        const int bias = int(lo-2*sub);
        const int take = (cnt+bias+1)/2;
        int len = length(std::max(2*d_+1,cnt+d_));
        Vec neg = q;
        for (int j = 1; j <= d_; j += 2) neg[j] = F(0)-neg[j];
        neg.resize(len,F(0));
        run(neg,false);
        Vec next;
        {
            Vec f = q;
            f.resize(len,F(0));
            run(f,false);
            for (int j = 0; j < len; ++j) f[j] = f[j]*neg[j];
            run(f,true);
            next.reserve(d_+1);
            for (int j = 0; j <= d_; ++j) next.push_back(f[2*j]);
        }
        auto half = extract(next,sub,take);
        Vec up(len,F(0));
        for (int i = 0; i < take; ++i) up[2*i] = half[i];
        run(up,false);
        for (int j = 0; j < len; ++j) up[j] = up[j]*neg[j];
        run(up,true);
        // The product degree is < cnt+bias+d_; len >= cnt+d_.
        return Vec(up.begin()+bias,up.begin()+bias+cnt);
    }

public:
    RecurrenceWindow(const Vec& coeff, std::uint64_t start, int count, Transform transform)
        : d_(0), m_(count), transform_(std::move(transform)) {
        if (coeff.empty() || count < 0) throw std::invalid_argument("invalid recurrence");
        if (coeff.size() > INT_MAX/8 || count > INT_MAX/8)
            throw std::length_error("recurrence window size");
        d_ = int(coeff.size());
        q_.reserve(d_+1);
        q_.push_back(F(1));
        for (const auto& c : coeff) q_.push_back(F(0)-c);
        if (m_) window_ = extract(q_,__int128_t(start)-d_+1,d_+m_-1);
    }

    Vec apply(const Vec& initial) {
        if (initial.size() != std::size_t(d_))
            throw std::invalid_argument("initial size");
        if (!m_) return {};
        Vec p = middle(initial,q_,0,d_);
        return middle(std::move(p),window_,d_-1,m_);
    }

    Vec transpose(const Vec& weights) {
        if (weights.size() != std::size_t(m_)) throw std::invalid_argument("weights size");
        if (!m_) return Vec(d_,F(0));
        // Reversed gradient w.r.t. p, then reversed initial gradient.
        Vec v = middle(Vec(weights.rbegin(),weights.rend()),window_,m_-1,d_);
        Vec x = middle(std::move(v),q_,0,d_);
        std::reverse(x.begin(),x.end());
        return x;
    }
};
} // namespace eez::fast
