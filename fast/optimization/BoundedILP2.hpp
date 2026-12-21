#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/BoundedILP2.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/BoundedILP2.hpp.html
#include <algorithm>
#include <boost/multiprecision/cpp_int.hpp>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::ilp2 {
using Integer = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,
                                               boost::multiprecision::et_off>;
struct Box { long long xl, xr, yl, yr; };       // Inclusive.
struct Constraint { long long a, b, c; };        // a*x + b*y <= c.
struct Solution { long long x, y; Integer value; };

namespace detail {
using Z = Integer;

inline Z floor_div(const Z& x, const Z& d) {
    Z q = x / d; // d > 0
    if (x < 0 && q*d != x) --q;
    return q;
}
inline Z ceil_div(const Z& x, const Z& d) { return -floor_div(-x, d); }

// Restrict [l, r] by a*t <= c.
inline bool clip(const Z& a, const Z& c, Z& l, Z& r) {
    if (a > 0) r = std::min(r, floor_div(c, a));
    else if (a < 0) l = std::max(l, ceil_div(-c, -a));
    else if (c < 0) return false;
    return l <= r;
}

// Rational affine function (m*t+c)/d, d > 0.
struct Line {
    Z m, c, d;
    Z eval(const Z& t) const { return floor_div(m*t+c, d); }

    Z sum(const Z& l, const Z& r) const {
        // Sum floors over [l,r] by Euclidean descent. First normalize signs.
        Z a=m, b=m*l+c, mod=d, n=r-l+1;
        Z q=floor_div(a,mod), w=floor_div(b,mod);
        Z z=(n-1)*n/2*q + n*w;
        a -= q*mod;
        b -= w*mod;
        for (;;) {
            Z y=a*n+b;
            if (y < mod) return z;
            n=y/mod;
            b=y%mod;
            std::swap(a,mod);
            if (a >= mod) { z += (n-1)*n/2*(a/mod); a %= mod; }
            if (b >= mod) { z += n*(b/mod); b %= mod; }
        }
    }
};

struct Piece { Z start; Line line; };

// Lower envelope on integer abscissae. Each new line has a smaller slope.
inline std::vector<Piece> envelope(std::vector<Line> lines, const Z& l, const Z& r) {
    std::sort(lines.begin(), lines.end(), [](const Line& x, const Line& y) {
        Z diff=x.m*y.d-y.m*x.d;
        if (diff != 0) return diff > 0;
        return x.c*y.d < y.c*x.d;
    });
    std::vector<Piece> hull;
    hull.reserve(lines.size());
    for (auto& x : lines) {
        Z start=l;
        while (!hull.empty()) {
            const auto& y=hull.back().line;
            Z den=y.m*x.d-x.m*y.d;
            if (den == 0) { start=r+1; break; }
            start=ceil_div(x.c*y.d-y.c*x.d, den);
            if (start > hull.back().start) break;
            hull.pop_back();
        }
        if (hull.empty()) start=l;
        if (start <= r) hull.push_back({std::move(start), std::move(x)});
    }
    return hull;
}

// For coprime (p,q), return u,v such that p*u+q*v=1.
inline std::pair<Z,Z> bezout(Z p, Z q) {
    bool pneg=p<0, qneg=q<0;
    if (pneg) p=-p;
    if (qneg) q=-q;
    Z a=1, b=0, c=0, d=1;
    while (q != 0) {
        Z k=p/q;
        Z u=p-k*q; p=q; q=u;
        u=a-k*c; a=c; c=u;
        u=b-k*d; b=d; d=u;
    }
    return {pneg ? -a : a, qneg ? -b : b};
}

// Find the first integer column with some integer s in [-V(t), U(t)].
inline std::optional<Z> first(const Line& U, const Line& V, Z l, Z r) {
    Z slope=U.m*V.d+V.m*U.d, constant=U.c*V.d+V.c*U.d;
    if (!clip(-slope,constant,l,r)) return std::nullopt;
    if (slope == 0 && constant == 0) {
        // Equality on the entire piece: solve m*t == -c (mod d).
        Z g=boost::multiprecision::gcd(U.m,U.d);
        if (U.c%g != 0) return std::nullopt;
        Z period=U.d/g;
        Z inverse=bezout(U.m/g,period).first;
        Z offset=(-(U.c/g)*inverse-l)%period;
        if (offset < 0) offset+=period;
        if (l+offset > r) return std::nullopt;
        return l+offset;
    }
    if (U.eval(l)+V.eval(l) >= 0) return l;
    // Clipping before summing ensures each column count is nonnegative.
    auto prefix=[&](const Z& k) { return U.sum(l,k)+V.sum(l,k)+k-l+1; };
    if (l == r || prefix(r) == 0) return std::nullopt;
    Z lo=l, hi=r;
    while (hi-lo > 1) {
        Z mid=lo+(hi-lo)/2;
        if (prefix(mid) > 0) hi=mid;
        else lo=mid;
    }
    return hi;
}
} // namespace detail

// Minimize (px*x+py*y, x, y) lexicographically over the integer points.
inline std::optional<Solution> minimize(Box box, const std::vector<Constraint>& constraints,
                                        long long px, long long py) {
    using namespace detail;
    if (box.xl > box.xr || box.yl > box.yr) return std::nullopt;
    Z p=px, q=py;
    if (p == 0 && q == 0) p=1; // Lexicographic tie-break.
    Z g=boost::multiprecision::gcd(p,q);
    p/=g;
    q/=g;
    auto [u,v]=bezout(p,q);
    // Unimodular transform: t=p*x+q*y, s=-v*x+u*y.
    // Inverse: x=u*t-q*s, y=v*t+p*s.
    Z L=p*(p<0 ? box.xr : box.xl) + q*(q<0 ? box.yr : box.yl);
    Z R=p*(p<0 ? box.xl : box.xr) + q*(q<0 ? box.yl : box.yr);
    std::vector<Line> plus, minus;
    auto insert=[&](Z a, Z b, Z c) {
        Z A=a*u+b*v, B=b*p-a*q;
        if (B == 0) return clip(A,c,L,R);
        if (B > 0) plus.push_back({-A,c,B});
        else minus.push_back({-A,c,-B});
        return true;
    };
    if (!insert(1,0,box.xr) || !insert(-1,0,-Z(box.xl)) ||
        !insert(0,1,box.yr) || !insert(0,-1,-Z(box.yl))) return std::nullopt;
    for (auto [a,b,c] : constraints) if (!insert(a,b,c)) return std::nullopt;
    auto hi=envelope(std::move(plus),L,R), neg=envelope(std::move(minus),L,R);
    std::size_t i=0, j=0;
    while (i < hi.size() && j < neg.size()) {
        Z l=std::max(hi[i].start,neg[j].start);
        Z a=i+1 < hi.size() ? hi[i+1].start : R+1;
        Z b=j+1 < neg.size() ? neg[j+1].start : R+1;
        const Line& U=hi[i].line;
        const Line& V=neg[j].line;
        if (a <= b) ++i;
        if (a >= b) ++j;
        auto t=first(U,V,l,std::min(a,b)-1);
        if (!t) continue;
        // At fixed t, one endpoint minimizes x, breaking any ties by y.
        Z s=(q<0 || (q==0 && p>0)) ? -V.eval(*t) : U.eval(*t);
        Z x=u*(*t)-q*s, y=v*(*t)+p*s;
        if (x<box.xl || x>box.xr || y<box.yl || y>box.yr)
            throw std::logic_error("BoundedILP2: invalid witness");
        for (auto h : constraints) if (h.a*x+h.b*y > h.c)
            throw std::logic_error("BoundedILP2: invalid witness");
        return Solution{static_cast<long long>(x), static_cast<long long>(y), x*px+y*py};
    }
    return std::nullopt;
}
} // namespace eez::fast::ilp2
