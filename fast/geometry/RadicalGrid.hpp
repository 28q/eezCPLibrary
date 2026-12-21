#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RadicalGrid.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/RadicalGrid.hpp.html
#include "../optimization/BoundedILP2.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Intersections of radical-affine half-planes on a finite integer box.
// All approximate square roots are integer floors with proven error bands.
class RadicalGrid {
public:
    using Box = ilp2::Box;
    using Z = ilp2::Integer;
    struct Term { long long a,b,c; std::uint64_t d; }; // (a*x+b*y+c)*sqrt(d)
    enum class Op { LE, LT, EQ, GE, GT };
    struct Row { std::vector<Term> terms; Op op; };
    struct Stats { Z count = 0, sum_x = 0, sum_y = 0; };
    struct Form {
        Box box;
        Z a,b,c,error;
        int bits;
        int sign(long long x,long long y) const {
            if (x < box.xl || x > box.xr || y < box.yl || y > box.yr)
                throw std::out_of_range("RadicalGrid: point");
            Z v = a*x+b*y+c;
            return int(v > error)-int(v < -error);
        }
    };

private:
    using U = std::uint64_t;
    using Line = ilp2::detail::Line;
    struct Affine {
        Z a = 0, b = 0, c = 0;
        Z bound(Box box) const {
            Z hi = a*(a > 0 ? box.xr : box.xl)+b*(b > 0 ? box.yr : box.yl)+c;
            Z lo = a*(a > 0 ? box.xl : box.xr)+b*(b > 0 ? box.yl : box.yr)+c;
            return std::max(hi,-lo);
        }
    };
    struct Radical { Affine f; U d; };
    struct Strip { Z l,r; Line up,neg; };
    Stats stats_;
    std::vector<Strip> strips_;

    static U root(U v) {
        U a = 0;
        for (U bit = U(1)<<31; bit; bit >>= 1) {
            U b = a+bit;
            if (b*b <= v) a = b;
        }
        return a;
    }
    static Z dyadic(U d,int bits) {
        Z v = Z(d)<<(2*bits);
        Z a = Z(1)<<((boost::multiprecision::msb(v)+2)/2);
        for (;;) {
            Z b = (a+v/a)>>1;
            if (b >= a) return a;
            a = std::move(b);
        }
    }
    static bool empty(Box b) { return b.xl > b.xr || b.yl > b.yr; }

    static Form make(Box box,const std::vector<Term>& terms,std::size_t budget) {
        if (terms.size() > 1024) throw std::length_error("RadicalGrid: row terms");
        std::vector<Radical> irr;
        Affine sum;
        for (auto [a,b,c,d] : terms) {
            if (!d || (!a && !b && !c)) continue;
            U r = root(d);
            if (r*r == d) {
                sum.a += Z(a)*r;
                sum.b += Z(b)*r;
                sum.c += Z(c)*r;
                continue;
            }
            // Group equal square classes without factoring the radicands.
            bool found = false;
            for (auto& t : irr) {
                U g = std::gcd(t.d,d), p = root(t.d/g), q = root(d/g);
                if (p*p != t.d/g || q*q != d/g) continue;
                t.f.a = t.f.a*p+Z(a)*q;
                t.f.b = t.f.b*p+Z(b)*q;
                t.f.c = t.f.c*p+Z(c)*q;
                t.d = g;
                found = true;
                break;
            }
            if (!found) {
                if (irr.size() == 8) throw std::length_error("RadicalGrid: radical classes");
                irr.push_back({{a,b,c},d});
            }
        }
        Z err = 0, h = sum.bound(box);
        int k = 0;
        for (auto& t : irr) {
            Z v = t.f.bound(box);
            if (v == 0) continue;
            ++k;
            err += v;
            h += v*(root(t.d)+1);
        }
        // The nonzero roots of the monic product over all sign choices
        // have product of modulus >= 1, even if some conjugates vanish.
        int bits = k ? 1+int(boost::multiprecision::msb(err)+1)+
                           ((1<<k)-1)*int(boost::multiprecision::msb(h)+1) : 0;
        if (std::size_t(bits) > budget) throw std::length_error("RadicalGrid: precision");
        Z scale = Z(1)<<bits;
        Form out{box,sum.a*scale,sum.b*scale,sum.c*scale,err,bits};
        for (auto& t : irr) if (t.f.bound(box) != 0) {
            Z a = dyadic(t.d,bits);
            out.a += t.f.a*a;
            out.b += t.f.b*a;
            out.c += t.f.c*a;
        }
        return out;
    }

    // Sum z_i, i*z_i and z_i^2 where z_i=floor((a*i+b)/m).
    struct Moments { Z s,w,q; };
    static Moments moments(const Z& n,Z a,Z b,const Z& m) {
        Z u = ilp2::detail::floor_div(a,m), v = ilp2::detail::floor_div(b,m);
        a -= u*m;
        b -= v*m;
        Z h = (a*(n-1)+b)/m, s1 = n*(n-1)/2, s2 = s1*(2*n-1)/3;
        Z s = 0,w = 0,q = 0;
        if (h > 0) {
            auto t = moments(h,m,m-b+a-1,a);
            s = n*h-t.s;
            w = s1*h-(t.q-t.s)/2;
            q = n*h*h-2*t.w-t.s;
        }
        return {s+u*s1+v*n, w+u*s2+v*s1,
                q+2*(u*w+v*s)+u*u*s2+2*u*v*s1+v*v*n};
    }
    void append(Z l,Z r,const Line& u,const Line& v) {
        if (!ilp2::detail::clip(-u.m*v.d-v.m*u.d,u.c*v.d+v.c*u.d,l,r)) return;
        Z n = r-l+1;
        auto a = moments(n,u.m,u.m*l+u.c,u.d);
        auto b = moments(n,v.m,v.m*l+v.c,v.d);
        Z total = a.s+b.s+n;
        if (!total) return;
        stats_.count += total;
        stats_.sum_x += l*total+a.w+b.w+n*(n-1)/2;
        stats_.sum_y += (a.q+a.s-b.q-b.s)/2;
        strips_.push_back({l,r,u,v});
    }

public:
    static Form compile(Box box,const std::vector<Term>& terms) {
        if (empty(box)) throw std::invalid_argument("RadicalGrid: empty domain");
        return make(box,terms,1'000'000);
    }
    RadicalGrid(Box box,const std::vector<Row>& rows,std::size_t budget = 1'000'000) {
        if (empty(box)) return;
        Z l = box.xl, r = box.xr;
        std::vector<Line> up{Line{0,box.yr,1}}, neg{Line{0,-Z(box.yl),1}};
        auto add = [&](Z a,Z b,Z c) {
            // a*x+b*y <= c; reduce the integer normal before enveloping.
            if (b == 0) {
                if (!ilp2::detail::clip(a,c,l,r)) l = 1, r = 0;
                return;
            }
            Z g = boost::multiprecision::gcd(a,b);
            if (g > 1) {
                a /= g;
                b /= g;
                c = ilp2::detail::floor_div(c,g);
            }
            if (b > 0) up.push_back({-a,c,b});
            else neg.push_back({-a,c,-b});
        };
        for (const auto& row : rows) {
            auto f = make(box,row.terms,budget);
            budget -= f.bits;
            switch (row.op) {
                case Op::LE: add(f.a,f.b,f.error-f.c); break;
                case Op::LT: add(f.a,f.b,-f.error-1-f.c); break;
                case Op::GE: add(-f.a,-f.b,f.error+f.c); break;
                case Op::GT: add(-f.a,-f.b,-f.error-1+f.c); break;
                case Op::EQ:
                    add(f.a,f.b,f.error-f.c);
                    add(-f.a,-f.b,f.error+f.c);
                    break;
                default: throw std::invalid_argument("RadicalGrid: comparison");
            }
        }
        if (l > r) return;
        auto a = ilp2::detail::envelope(std::move(up),l,r);
        auto b = ilp2::detail::envelope(std::move(neg),l,r);
        std::size_t i = 0,j = 0;
        while (i < a.size() && j < b.size()) {
            Z e = i+1 == a.size() ? r+1 : a[i+1].start;
            Z f = j+1 == b.size() ? r+1 : b[j+1].start;
            append(std::max(a[i].start,b[j].start),std::min(e,f)-1,a[i].line,b[j].line);
            if (e <= f) ++i;
            if (f <= e) ++j;
        }
    }
    Stats stats() const { return stats_; }
    std::optional<std::pair<long long,long long>> column(long long x) const {
        auto it = std::lower_bound(strips_.begin(),strips_.end(),x,
            [](const Strip& s,long long q) { return s.r < q; });
        if (it == strips_.end() || it->l > x) return std::nullopt;
        Z lo = -it->neg.eval(x), hi = it->up.eval(x);
        if (lo > hi) return std::nullopt;
        return std::pair{static_cast<long long>(lo),static_cast<long long>(hi)};
    }
};
} // namespace eez::fast
