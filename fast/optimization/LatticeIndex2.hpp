#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/LatticeIndex2.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/LatticeIndex2.hpp.html
#include "BoundedILP2.hpp"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::ilp2 {
// Index all feasible integer points by the tuple (px*x + py*y, x, y).
// No enumeration, including for a full signed 64-bit box.
class LatticeIndex2 {
    using Z = Integer;
    using Line = detail::Line;
    struct Moments { Z sum, weighted, square; };
    struct Slab {
        Z left, right, before, after, sum_before;
        Line upper, neg_lower;
        Z step = 0, a = 0, b = 0, error = 0;
        // Number of points strictly before t, assuming left <= t <= right+1.
        Z count(const Z& t) const {
            if (t == left) return before;
            if (step != 0) return before+(t-left+step-1)/step;
            return before+(t-left)+upper.sum(left,t-1)+neg_lower.sum(left,t-1);
        }
    };
    Z p_, q_, u_, v_, scale_, total_ = 0, sum_ = 0;
    std::vector<Slab> slabs_;

    // f[i] = floor((a*i+b)/m), i=0..n-1. Compute the sums of
    // f, i*f and f^2 jointly. After removing the affine part,
    // transpose the remaining staircase using the first index at each height.
    static Moments moments(const Z& n,Z a,Z b,const Z& m) {
        const Z A = detail::floor_div(a,m), B = detail::floor_div(b,m);
        a -= A*m;
        b -= B*m;
        const Z h = (a*(n-1)+b)/m, s1 = n*(n-1)/2, s2 = (2*n-1)*s1/3;
        Z f = 0, w = 0, sq = 0;
        if (h != 0) {
            const auto r = moments(h,m,m-b+a-1,a);
            f = n*h-r.sum;
            w = h*s1-(r.square-r.sum)/2;
            sq = n*h*h-2*r.weighted-r.sum;
        }
        return {f+A*s1+B*n, w+A*s2+B*s1,
                sq+2*(A*w+B*f)+A*A*s2+2*A*B*s1+B*B*n};
    }

    // Sum of normalized coordinates t with multiplicities in [l,r).
    static Z weighted(const Line& upper,const Line& neg_lower,const Z& l,const Z& r) {
        if (l == r) return 0;
        const Z n = r-l;
        const auto a = moments(n,upper.m,upper.m*l+upper.c,upper.d);
        const auto b = moments(n,neg_lower.m,neg_lower.m*l+neg_lower.c,neg_lower.d);
        return l*(a.sum+b.sum+n)+a.weighted+b.weighted+n*(n-1)/2;
    }

    // For f(t)=(a*t+c)/d, subtract the exact mean fractional part
    // (d-g+2r)/(2d), where g=gcd(a,d), r=c mod g. Each full period is
    // then exact. A q-block for a convergent p/q differs from the q-grid
    // by <1 in total (one-sided drift <1/q, at most one wrap), hence
    // from q times the mean by <=2. Greedy blocks in the remainder are
    // bounded in number by the sum of the Euclidean quotients.
    static Z correction(const Line& f,Z& error) {
        Z x = f.d, y = f.m%f.d;
        if (y < 0) y += x;
        while (y != 0) {
            error += 2*(x/y);
            x %= y;
            std::swap(x,y);
        }
        Z r = f.c%x;
        if (r < 0) r += x;
        return x-2*r;
    }

    void add(const Line& upper,const Line& neg_lower,Z l,Z r) {
        const Z slope = upper.m*neg_lower.d + neg_lower.m*upper.d;
        const Z base = upper.c*neg_lower.d + neg_lower.c*upper.d;
        if (!detail::clip(-slope,base,l,r)) return;
        if (slope == 0 && base == 0) {
            // A line rather than a strip: one point every "step" columns.
            auto t = detail::first(upper,neg_lower,l,r);
            if (!t) return;
            Z step = upper.d/boost::multiprecision::gcd(upper.m,upper.d);
            Z size = 1+(r-*t)/step;
            slabs_.push_back({*t,r,total_,total_+size,sum_,upper,neg_lower,step});
            total_ += size;
            sum_ += scale_*size*(2*(*t)+(size-1)*step)/2;
            return;
        }
        const Z size = upper.sum(l,r)+neg_lower.sum(l,r)+r-l+1;
        if (size == 0) return;
        slabs_.push_back({l,r,total_,total_+size,sum_,upper,neg_lower});
        auto& s = slabs_.back();
        s.a = slope;
        s.b = (2*l-1)*slope+2*base;
        s.b += correction(upper,s.error)*neg_lower.d;
        s.b += correction(neg_lower,s.error)*upper.d;
        total_ += size;
        if (scale_ != 0) sum_ += scale_*weighted(upper,neg_lower,l,r+1);
    }

    auto covering(const Z& t) const {
        return std::lower_bound(slabs_.begin(),slabs_.end(),t,
                                [](const Slab& s,const Z& a) { return s.right < a; });
    }
    // First column whose cumulative point count is greater than k.
    struct Position { const Slab& slab; Z t, offset; };
    Position locate(const Z& k) const {
        const auto& s = *std::upper_bound(slabs_.begin(),slabs_.end(),k,
                                [](const Z& a,const Slab& x) { return a < x.after; });
        const Z local = k-s.before;
        if (s.step != 0) return {s,s.left+local*s.step,0};
        if (s.left == s.right) return {s,s.left,local};
        const Z denom = 2*s.upper.d*s.neg_lower.d;
        const Z low = (local-s.error)*denom, high = (local+s.error)*denom;
        Z l = s.left, r = s.right;
        while (l < r) {
            const Z mid = l+(r-l+1)/2, n = mid-s.left;
            // Fast exact decision away from the uncertainty interval.
            const Z guess = n*(n*s.a+s.b);
            if (guess <= low || (guess <= high && s.count(mid) <= k)) l = mid;
            else r = mid-1;
        }
        return {s,l,k-s.count(l)};
    }
    bool ascending() const { return q_ < 0 || (q_ == 0 && p_ > 0); }

public:
    LatticeIndex2(Box box,const std::vector<Constraint>& rows,long long px,long long py)
        : p_(px), q_(py), scale_(boost::multiprecision::gcd(p_,q_)) {
        if (box.xl > box.xr || box.yl > box.yr) return;
        if (scale_ == 0) p_ = 1;
        else { p_ /= scale_; q_ /= scale_; }
        const auto uv = detail::bezout(p_,q_);
        u_ = uv.first;
        v_ = uv.second;
        // t=p*x+q*y, s=-v*x+u*y. Inverse x=u*t-q*s, y=v*t+p*s.
        Z L = p_*(p_<0 ? box.xr : box.xl) + q_*(q_<0 ? box.yr : box.yl);
        Z R = p_*(p_<0 ? box.xl : box.xr) + q_*(q_<0 ? box.yl : box.yr);
        std::vector<Line> up, neg;
        auto insert = [&](Z a,Z b,Z c) {
            Z A = a*u_+b*v_, B = b*p_-a*q_;
            if (B == 0) return detail::clip(A,c,L,R);
            if (B > 0) up.push_back({-A,c,B});
            else neg.push_back({-A,c,-B});
            return true;
        };
        if (!insert(1,0,box.xr) || !insert(-1,0,-Z(box.xl)) ||
            !insert(0,1,box.yr) || !insert(0,-1,-Z(box.yl))) return;
        for (auto [a,b,c] : rows) if (!insert(a,b,c)) return;
        auto hi = detail::envelope(std::move(up),L,R);
        auto lo = detail::envelope(std::move(neg),L,R);
        std::size_t i = 0, j = 0;
        while (i < hi.size() && j < lo.size()) {
            Z a = i+1 < hi.size() ? hi[i+1].start : R+1;
            Z b = j+1 < lo.size() ? lo[j+1].start : R+1;
            add(hi[i].line,lo[j].line,std::max(hi[i].start,lo[j].start),std::min(a,b)-1);
            if (a <= b) ++i;
            if (a >= b) ++j;
        }
    }

    Integer size() const { return total_; }

    std::optional<Solution> select(const Integer& k) const {
        if (k < 0 || k >= total_) return std::nullopt;
        auto [slab,t,d] = locate(k);
        Z s = ascending() ? d-slab.neg_lower.eval(t) : slab.upper.eval(t)-d;
        return Solution{static_cast<long long>(u_*t-q_*s),
                        static_cast<long long>(v_*t+p_*s),scale_*t};
    }

    std::optional<Integer> rank(long long x,long long y) const {
        const Z t = p_*x+q_*y;
        auto it = covering(t);
        if (it == slabs_.end() || t < it->left) return std::nullopt;
        const Z s = u_*y-v_*x, lo = -it->neg_lower.eval(t), hi = it->upper.eval(t);
        if (s < lo || s > hi) return std::nullopt;
        return it->count(t)+(ascending() ? s-lo : hi-s);
    }

    Integer count_less(const Integer& z) const {
        if (scale_ == 0) return z > 0 ? total_ : Z(0);
        const Z t = detail::ceil_div(z,scale_);
        auto it = covering(t);
        if (it == slabs_.end()) return total_;
        return t <= it->left ? it->before : it->count(t);
    }

    Integer prefix_sum(const Integer& k) const {
        if (k < 0 || k > total_) throw std::out_of_range("invalid prefix length");
        if (k == 0 || scale_ == 0) return 0;
        if (k == total_) return sum_;
        auto [s,t,d] = locate(k);
        if (s.step != 0) {
            const Z n = k-s.before;
            return s.sum_before+scale_*n*(2*s.left+(n-1)*s.step)/2;
        }
        return s.sum_before+scale_*(weighted(s.upper,s.neg_lower,s.left,t)+d*t);
    }
};
} // namespace eez::fast::ilp2
