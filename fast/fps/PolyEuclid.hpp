#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PolyEuclid.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html
#include <algorithm>
#include <climits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Exact field, low coefficient first, empty zero. Conv(a,b) is an ordinary
// full linear convolution (not a cyclic or truncated product).
template<class F, class Conv>
class PolyEuclid {
public:
    using Poly = std::vector<F>;
    struct Bezout { Poly gcd, x, y; };
private:
    struct Mat { Poly a, b, c, d; };
    Conv conv_;

    static int len(const Poly& a) { return int(a.size()); }
    static void trim(Poly& a) {
        while (!a.empty() && a.back() == F(0)) a.pop_back();
    }
    static void normalize(Poly& a) {
        if (a.size() > INT_MAX/16) throw std::length_error("PolyEuclid: size");
        trim(a);
    }
    static void scale(Poly& a, F k) {
        for (auto& x : a) x = x*k;
    }
    static Poly sub(Poly a, const Poly& b) {
        if (a.size() < b.size()) a.resize(b.size(), F(0));
        for (int i = 0; i < len(b); ++i) a[i] = a[i] - b[i];
        trim(a);
        return a;
    }
    static Poly add(Poly a, const Poly& b) {
        if (a.size() < b.size()) a.resize(b.size(), F(0));
        for (int i = 0; i < len(b); ++i) a[i] = a[i] + b[i];
        trim(a);
        return a;
    }
    Poly product(const Poly& a, const Poly& b) const {
        if (a.empty() || b.empty()) return {};
        if (std::min(len(a), len(b)) <= 24) {
            Poly c(a.size()+b.size()-1,F(0));
            for (int i = 0; i < len(a); ++i)
                for (int j = 0; j < len(b); ++j)
                    c[i+j] = c[i+j] + a[i]*b[j];
            return c;
        }
        Poly c = conv_(a,b);
        if (c.size() != a.size()+b.size()-1)
            throw std::invalid_argument("PolyEuclid: convolution length");
        return c;
    }
    Poly reciprocal(const Poly& a, int count) const {
        Poly b{a[0].inv()};
        for (int k = 1; k < count; k *= 2) {
            int l = std::min(2*k,count);
            Poly part(a.begin(),a.begin()+std::min(len(a),l));
            Poly t = product(part,b);
            t.resize(l,F(0));
            t.erase(t.begin(),t.begin()+k);
            t = product(b,t);
            b.resize(l,F(0));
            for (int i = k; i < l; ++i) b[i] = F(0) - t[i-k];
        }
        return b;
    }
    std::pair<Poly,Poly> divmod(Poly a, const Poly& b) const {
        if (len(a) < len(b)) return {Poly{},std::move(a)};
        int m = len(a)-len(b)+1;
        Poly q;
        if (std::min(m,len(b)) <= 48) {
            F z = b.back().inv();
            q.resize(m,F(0));
            for (int i = m-1; i >= 0; --i) {
                F k = a[i+len(b)-1]*z;
                q[i] = k;
                for (int j = 0; j < len(b); ++j) a[i+j] = a[i+j] - b[j]*k;
            }
        } else {
            Poly x(a.rbegin(),a.rbegin()+m);
            Poly y(b.rbegin(),b.rbegin()+std::min(m,len(b)));
            q = product(x,reciprocal(y,m));
            q.resize(m,F(0));
            std::reverse(q.begin(),q.end());
            Poly t = product(q,b);
            for (int i = 0; i < len(b)-1; ++i) a[i] = a[i] - t[i];
        }
        a.resize(b.size()-1,F(0));
        trim(a);
        return {std::move(q),std::move(a)};
    }

    static Mat identity() { return {Poly{F(1)}, {}, {}, Poly{F(1)}}; }
    Poly dot(const Poly& a, const Poly& b, const Poly& u, const Poly& v) const {
        return add(product(a,u),product(b,v));
    }
    void step(Mat& h, const Poly& q) const {
        h.a = sub(std::move(h.a),product(q,h.c));
        h.b = sub(std::move(h.b),product(q,h.d));
        h.a.swap(h.c);
        h.b.swap(h.d);
    }
    Mat compose(const Mat& l, const Mat& r) const {
        return {dot(l.a,l.b,r.a,r.c),dot(l.a,l.b,r.b,r.d),
                dot(l.c,l.d,r.a,r.c),dot(l.c,l.d,r.b,r.d)};
    }
    // Product of Euclidean steps up to the first second remainder below h.
    // While its divisor has degree >= h the accumulated row degrees
    // are <= n-h, so coefficients of degree < 2h-n cannot affect a step.
    Mat reduce(const Poly& a, const Poly& b, int h) const {
        if (len(b) <= h) return identity();
        int n = len(a)-1, discard = 2*h-n;
        if (discard > 0) {
            Poly u(a.begin()+discard,a.end()), v(b.begin()+discard,b.end());
            return reduce(u,v,h-discard);
        }
        if (n <= 96) {
            Mat t = identity();
            Poly u = a, v = b;
            while (len(v) > h) {
                auto [q,r] = divmod(std::move(u),v);
                step(t,q);
                u = std::move(v);
                v = std::move(r);
            }
            return t;
        }
        int mid = (n+h+1)/2;
        Mat t = reduce(a,b,mid);
        Poly u = dot(t.a,t.b,a,b), v = dot(t.c,t.d,a,b);
        if (len(v) <= h) return t;
        auto [q,r] = divmod(std::move(u),v);
        step(t,q);
        if (len(r) <= h) return t;
        return compose(reduce(v,r,h),t);
    }

public:
    explicit PolyEuclid(Conv conv) : conv_(std::move(conv)) {}
    std::pair<Poly,Poly> divide(Poly a, Poly b) const {
        normalize(a);
        normalize(b);
        if (b.empty()) throw std::invalid_argument("PolyEuclid: zero divisor");
        return divmod(std::move(a),b);
    }
    Bezout extended(Poly a, Poly b) const {
        normalize(a);
        normalize(b);
        bool swapped = len(a) < len(b);
        if (swapped) a.swap(b);
        if (a.empty()) return {};
        Mat t = reduce(a,b,0);
        Poly g = dot(t.a,t.b,a,b);
        F z = g.back().inv();
        scale(g,z);
        scale(t.a,z);
        scale(t.b,z);
        if (swapped) t.a.swap(t.b);
        return {std::move(g),std::move(t.a),std::move(t.b)};
    }
    std::optional<Poly> inverse(Poly a, Poly m) const {
        normalize(a);
        normalize(m);
        if (m.empty()) throw std::invalid_argument("PolyEuclid: zero modulus");
        if (m.size() == 1) return Poly{};
        auto eg = extended(std::move(a),m);
        if (eg.gcd.size() != 1) return std::nullopt;
        return divmod(std::move(eg.x),m).second;
    }
    // Reduced P/Q, Q monic, A*Q = P mod m; return nullopt if impossible.
    std::optional<std::pair<Poly,Poly>> reconstruct(Poly a, Poly m, int u, int v) const {
        normalize(a);
        normalize(m);
        if (u < 0 || v < 0 || u >= len(m)-1 || v >= len(m)-1-u)
            throw std::invalid_argument("PolyEuclid: reconstruction degrees");
        a = divmod(std::move(a),m).second;
        Mat t = reduce(m,a,u+1);
        Poly num = dot(t.c,t.d,m,a), den = std::move(t.d);
        // Every admissible answer is the same fraction by the degree bound.
        // Cancellation can lose the congruence, hence check it again.
        Poly g = extended(num,den).gcd;
        num = divmod(std::move(num),g).first;
        den = divmod(std::move(den),g).first;
        if (len(num) > u+1 || len(den) > v+1) return std::nullopt;
        if (!divmod(sub(product(a,den),num),m).second.empty()) return std::nullopt;
        F z = den.back().inv();
        scale(num,z);
        scale(den,z);
        return std::pair{std::move(num),std::move(den)};
    }
};
} // namespace eez::fast
