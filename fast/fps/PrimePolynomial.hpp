#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PrimePolynomial.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
// Runtime prime field. Monic inputs and factors, low coefficients first.
// Only discovery of equal-degree splits is randomized; verification is exact.
class PrimePolynomial {
public:
    using Poly = std::vector<int>;
    struct Factor { Poly factor; int multiplicity; };

private:
    int p_;
    using I = std::int64_t;
    static int deg(const Poly& f) { return int(f.size()) - 1; }
    static void trim(Poly& f) {
        while (!f.empty() && !f.back()) f.pop_back();
    }
    bool valid(const Poly& f) const {
        return !f.empty() && f.size() <= 4097 && f.back() == 1 &&
               std::all_of(f.begin(), f.end(), [&](int x){ return 0 <= x && x < p_; });
    }
    void check(const Poly& f) const {
        if (f.size() > 4097) throw std::length_error("polynomial degree");
        if (!valid(f)) throw std::invalid_argument("expected a monic prime-field polynomial");
    }
    int sub(int x, int y) const { return x < y ? x + (p_ - y) : x - y; }
    int mul(int x, int y) const { return int(I(x)*y % p_); }
    Poly monic(Poly f) const {
        if (f.empty() || f.back() == 1) return f;
        int x = f.back(), scale = 1;
        for (int k = p_-2; k; k /= 2, x = mul(x,x))
            if (k & 1) scale = mul(scale,x);
        for (int& c : f) c = mul(c,scale);
        return f;
    }
    // g is monic and nonzero. The quotient is requested only for exact divisions.
    Poly divide(Poly a, const Poly& g, bool quotient = false) const {
        int d = deg(g);
        if (deg(a) < d) return quotient ? Poly{} : std::move(a);
        Poly q;
        if (quotient) q.resize(a.size()-d);
        for (int i = deg(a)-d; i >= 0; --i) {
            int x = a[i+d];
            if (quotient) q[i] = x;
            if (x) for (int j = 0; j < d; ++j)
                a[i+j] = sub(a[i+j],mul(x,g[j]));
        }
        if (quotient) return q;
        a.resize(d);
        trim(a);
        return a;
    }
    Poly gcd(Poly f, Poly g) const {
        g = monic(std::move(g));
        while (!g.empty()) {
            Poly r = divide(std::move(f),g);
            f = std::move(g);
            g = monic(std::move(r));
        }
        return monic(std::move(f));
    }
    Poly product(const Poly& f, const Poly& g) const {
        if (f.empty() || g.empty()) return {};
        Poly h(f.size()+g.size()-1);
        for (int i = 0; i <= deg(f); ++i) if (f[i])
            for (int j = 0; j <= deg(g); ++j)
                h[i+j] = int((h[i+j]+I(f[i])*g[j])%p_);
        return h;
    }
    Poly power(Poly a, int k, const Poly& f) const {
        Poly b{1};
        while (k) {
            if (k & 1) b = divide(product(b,a),f);
            k /= 2;
            if (k) a = divide(product(a,a),f);
        }
        return b;
    }
    Poly minus_term(Poly a, int j) const {
        if (deg(a) < j) a.resize(j+1);
        a[j] = sub(a[j],1);
        trim(a);
        return a;
    }

    // Repeated Frobenius modulo a fixed f is linear over F_p.  A table
    // built before removing factors of f also works on a later divisor
    // after a final projection. Discard the table if the divisor halves.
    Poly frobenius(Poly x, const Poly& f, std::vector<Poly>& table) const {
        int n = deg(f);
        if (n < 24 || p_ < 257) return power(std::move(x),p_,f);
        if (table.empty() || int(table.size()) > 2*n) {
            table.clear();
            table.emplace_back(n,0);
            table[0][0] = 1;
            Poly b = power({0,1},p_,f);
            table.push_back(b);
            for (int j = 2; j < n; ++j)
                table.push_back(divide(product(table.back(),b),f));
            for (auto& col : table) col.resize(n);
        }
        int m = int(table.size());
        std::vector<std::uint64_t> sum(m);
        for (int i = 0; i <= deg(x); ++i) {
            std::uint64_t coeff = x[i];
            for (int j = 0; j < m; ++j) sum[j] += coeff*table[i][j];
            // (p-1) + 4(p-1)^2 < 2^64 for every allowed p.
            if ((i&3) == 3) for (auto& a : sum) a %= p_;
        }
        Poly y(m);
        for (int j = 0; j < m; ++j) y[j] = int(sum[j]%p_);
        trim(y);
        if (m == n) return y;
        return divide(std::move(y),f);
    }

    // The trace of a uniform residue is independent and uniform in F_p on
    // each degree-d component, even when p divides d.
    bool split(const Poly& f, int d, int mult, int attempts, std::mt19937_64& rng,
               std::vector<Factor>& out) const {
        std::uniform_int_distribution<int> draw(0,p_-1);
        std::vector<Poly> stack{f};
        while (!stack.empty()) {
            Poly a = std::move(stack.back());
            stack.pop_back();
            int n = deg(a);
            if (n == d) {
                out.push_back({std::move(a),mult});
                continue;
            }
            bool found = false;
            for (int trial = 0; trial < attempts; ++trial) {
                Poly x(n), trace(n);
                for (int& y : x) y = draw(rng);
                trim(x);
                for (int j = 0; j < d; ++j) {
                    if (j) x = power(std::move(x),p_,a);
                    for (int i = 0; i <= deg(x); ++i)
                        trace[i] = int((I(trace[i])+x[i])%p_);
                }
                trim(trace);
                if (p_ != 2) trace = minus_term(power(std::move(trace),(p_-1)/2,a),0);
                Poly b = gcd(a,std::move(trace));
                if (deg(b) == 0 || deg(b) == n) continue;
                stack.push_back(divide(std::move(a),b,true));
                stack.push_back(std::move(b));
                found = true;
                break;
            }
            if (!found) return false;
        }
        return true;
    }
    bool distinct(Poly f, int mult, int attempts, std::mt19937_64& rng,
                  std::vector<Factor>& out) const {
        Poly x{0,1};
        std::vector<Poly> table;
        for (int d = 1; 2*d <= deg(f); ++d) {
            if (d < 4) x = power(std::move(x),p_,f);
            else x = frobenius(std::move(x),f,table);
            Poly g = gcd(f,minus_term(x,1));
            if (deg(g) == 0) continue;
            if (!split(g,d,mult,attempts,rng,out)) return false;
            f = divide(std::move(f),g,true);
            x = divide(std::move(x),f);
        }
        if (deg(f) > 0) out.push_back({std::move(f),mult});
        return true;
    }

public:
    explicit PrimePolynomial(int prime) : p_(prime) {
        if (p_ < 2) throw std::invalid_argument("prime");
        for (int d = 2; I(d)*d <= p_; ++d)
            if (p_%d == 0) throw std::invalid_argument("composite modulus");
    }

    bool irreducible(const Poly& f) const {
        check(f);
        int n = deg(f);
        if (n <= 1) return n == 1;
        std::vector<bool> test(n+1);
        int r = n;
        for (int d = 2; d*d <= r; ++d) if (r%d == 0) {
            test[n/d] = true;
            do r /= d; while (r%d == 0);
        }
        if (r > 1) test[n/r] = true;
        Poly x{0,1};
        std::vector<Poly> table;
        for (int i = 1; i <= n; ++i) {
            x = frobenius(std::move(x),f,table);
            if (test[i] && deg(gcd(f,minus_term(x,1))) > 0) return false;
        }
        return x == Poly{0,1};
    }

    // Distinct factors in degree then coefficient order. nullopt means only
    // that the attempt budget at one nontrivial split was exhausted.
    std::optional<std::vector<Factor>> factor(const Poly& input,
            std::uint64_t seed = 0x88642064ca17581bULL, int attempts = 64) const {
        check(input);
        if (attempts < 0) throw std::invalid_argument("negative split budget");
        std::mt19937_64 rng(seed);
        std::vector<Factor> out;
        Poly f = input;
        int scale = 1;
        while (deg(f) > 0) {
            Poly derivative(deg(f));
            for (int j = 1; j <= deg(f); ++j) derivative[j-1] = mul(j,f[j]);
            trim(derivative);
            Poly c = gcd(f,std::move(derivative));
            Poly w = divide(std::move(f),c,true);
            for (int i = 1; deg(w) > 0; ++i) {
                Poly y = gcd(w,c);
                Poly z = divide(std::move(w),y,true);
                if (deg(z) > 0 && !distinct(std::move(z),i*scale,attempts,rng,out))
                    return std::nullopt;
                w = std::move(y);
                c = divide(std::move(c),w,true);
            }
            if (deg(c) == 0) break;
            // The remaining factors have multiplicities divisible by p.
            f.resize(deg(c)/p_ + 1);
            for (int j = 0; j <= deg(f); ++j) f[j] = c[j*p_];
            scale *= p_;
        }
        std::sort(out.begin(),out.end(),[](const Factor& a, const Factor& b) {
            int i = deg(a.factor), j = deg(b.factor);
            return i != j ? i < j : a.factor < b.factor;
        });
        return out;
    }

    // Order-independent deterministic check; no use of the random splitter.
    bool verify(const Poly& f, const std::vector<Factor>& factors) const {
        check(f);
        if (factors.size() > std::size_t(deg(f))) return false;
        Poly left = f;
        for (std::size_t i = 0; i < factors.size(); ++i) {
            const auto& [a,m] = factors[i];
            if (!valid(a) || deg(a) == 0 || m <= 0 || m > deg(left)/deg(a))
                return false;
            for (std::size_t j = 0; j < i; ++j)
                if (a == factors[j].factor) return false;
            if (!irreducible(a)) return false;
            for (int k = 0; k < m; ++k) {
                if (!divide(left,a).empty()) return false;
                left = divide(std::move(left),a,true);
            }
        }
        return deg(left) == 0;
    }
};
} // namespace eez::fast
