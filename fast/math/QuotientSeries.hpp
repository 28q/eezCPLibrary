#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientSeries.hpp
// https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html
#include "QuotientAlgebra.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <algorithm>
#include <bit>
#include <concepts>
#include <cstdint>
#include <utility>
#include <optional>

namespace eez::fast {
namespace quotient_detail {
using U = std::uint64_t;

// A lower bound for 2^32 log2(x), with error < 2 units.
// Normalize to [1,2) in Q63. Each downward rounding loses < 2^-62
// in log2; after undoing the squarings their weighted sum is < 2^-62.
inline U log_lower(U x) {
    int e = int(std::bit_width(x))-1;
    U y = x << (63-e), r = e;
    for (int k = 0; k < 32; ++k) {
        __uint128_t z = __uint128_t(y)*y;
        int bit = int(z >> 127);
        y = U(z >> (63+bit));
        r = 2*r+bit;
    }
    return r;
}

// One-sided rounding makes corrections additive. No floating-point log.
class Grid {
    U n, first;
    int m, h;
    std::vector<int> bucket, threshold, primes;

    // Enumerate unordered triples. For equal partial products break ties
    // by descending exponent of the current prime. Unequal products can
    // never become equal after multiplying by fresh prime factors.
    struct Factor { int p, e, prev; };
    template<class F>
    void triples(const std::vector<Factor>& fac,int k,U i,U j,U d,const F& emit) const {
        if (k < 0) {
            auto at = [&](int x,int y,int z) {
                if (z <= h && bucket[x]+bucket[y] > threshold[z]) emit(x,y,z);
            };
            at(i,j,d);
            if (j != d) at(i,d,j);
            if (i != j) at(j,d,i);
            return;
        }
        auto [p,e,prev] = fac[k];
        if (e == 1) {
            if (i*p <= U(m)) triples(fac,prev,i*p,j,d,emit);
            if (i != j && j*p <= U(m)) triples(fac,prev,i,j*p,d,emit);
            if (j != d && d*p <= U(m)) triples(fac,prev,i,j,d*p,emit);
            return;
        }
        U pe = 1;
        for (int a = 0; a < e; ++a) pe *= p;
        for (U x = i; x <= U(m); x *= p) {
            U z = d*pe;
            for (U y = j; y <= U(m); y *= p) {
                if (i == j && x < y) break;
                if (z <= U(m) && (j != d || y >= z)) triples(fac,prev,x,y,z,emit);
                if (z == d) break;
                z /= p;
            }
            if (pe == 1) break;
            pe /= p;
        }
    }

    template<class F>
    void corrections(const F& emit) const {
        // Keep the sieve local to a block; discard numbers with a prime > m.
        for (U lo = first; lo <= n; lo += m) {
            int len = int(std::min<U>(m,n-lo+1));
            std::vector<U> rest(len);
            std::vector<int> head(len,-1);
            std::vector<Factor> fac;
            fac.reserve(3*len);
            for (int i = 0; i < len; ++i) rest[i] = lo+i;
            for (int p : primes) {
                for (int i = int((p-lo%p)%p); i < len; i += p) {
                    int e = 0;
                    do { rest[i] /= p; ++e; } while (rest[i]%p == 0);
                    fac.push_back({p,e,head[i]});
                    head[i] = int(fac.size())-1;
                }
            }
            for (int i = 0; i < len; ++i)
                if (rest[i] == 1) triples(fac,head[i],1,1,1,emit);
        }
    }

public:
    // limit is the maximum *output* length supported by convolution.
    Grid(U n_,int m_,int h_,int limit) : n(n_), m(m_), h(h_), bucket(m+1), threshold(h+1) {
        if (limit < 64) throw std::invalid_argument("QuotientSeries: convolution limit");
        U s = std::min<U>(m,(limit/2-2)/int(std::bit_width(unsigned(m))));
        U ln = log_lower(n);
        std::vector<bool> composite(m+1);
        for (int i = 1; i <= m; ++i) {
            U li = log_lower(i);
            bucket[i] = int(((li+2)*s >> 32)+1);
            if (i <= h) threshold[i] = int(((ln-li-2)*s) >> 32);
            if (i > 1 && !composite[i]) {
                primes.push_back(i);
                for (U j = U(i)*i; j <= U(m); j += i) composite[j] = true;
            }
        }
        // A missed triple satisfies log2(n/(ijd)) < (2 + 8s/2^32)/s.
        // Therefore n-ijd < 1.4 n/s. Use a slightly wider integer band.
        U width = (7*n)/(5*s);
        first = n > width ? n-width : 1;
    }

    template<class T,class Conv>
    void apply(const std::vector<T>& a,const std::vector<T>& b,
               std::vector<T>& out,const Conv& conv,bool square) const {
        using V = std::vector<T>;
        auto pack = [&](const V& f) {
            V v(bucket[m]+1,T(0));
            for (int i = 1; i <= m; ++i) v[bucket[i]] = v[bucket[i]]+f[i];
            return v;
        };
        {
            V x = pack(a);
            V c = square ? conv(x,x) : conv(x,pack(b));
            if (c.size() != 2*x.size()-1)
                throw std::invalid_argument("QuotientSeries: convolution shape");
            for (int i = 1; i < int(c.size()); ++i) c[i] = c[i-1]+c[i];
            for (int d = 1; d <= h; ++d)
                out[m+h-d] = c[std::min(threshold[d],int(c.size())-1)];
        }
        corrections([&](int i,int j,int d) {
            T t = a[i]*b[j];
            if (i != j) t = t+a[j]*b[i];
            out[m+h-d] = out[m+h-d]+t;
        });
    }
};

struct Ntt998 {
    using V = std::vector<daily::ntt998::mint>;
    V operator()(const V& a,const V& b) const {
        return daily::ntt998::convolution(a,b);
    }
};
} // namespace quotient_detail

// Prefix sums in increasing quotient order, exactly as in QuotientAlgebra.
// With Conv=nullptr_t use the hyperbola method. Otherwise Conv(a,b) must
// return an ordinary linear convolution preserving operand order.
template<class T,class Conv = std::nullptr_t>
class QuotientSeries : private QuotientAlgebra<T> {
    using Base = QuotientAlgebra<T>;
    using U = std::uint64_t;
    using V = std::vector<T>;
    U n;
    [[no_unique_address]] Conv conv;
    std::optional<quotient_detail::Grid> grid;

    void check(const V& f) const {
        if (f.size() != std::size_t(size())) throw std::invalid_argument("QuotientSeries: shape");
    }
    void require(const V& f,const T& a) const {
        check(f);
        if (!(f[0] == a)) throw std::invalid_argument("QuotientSeries: constant");
    }
    template<bool Solve,bool Reverse>
    V run_series(const V& f,const V& rhs,const T& unit) const {
        if constexpr (std::is_same_v<Conv,std::nullptr_t>) {
            return Base::template run<Solve,Reverse>(f,rhs,unit);
        } else {
            return Base::template run<Solve,Reverse>(f,rhs,unit,
                [&](const V& a,const V& b,V& out) {
                    grid->apply(a,b,out,conv,!Solve && &f == &rhs);
                });
        }
    }
    T leading_inverse(const V& f) const {
        check(f);
        if (f[0] == T(0)) throw std::domain_error("QuotientSeries: zero constant");
        return f[0].inv();
    }
    V without_one(V f) const {
        require(f,T(1));
        for (auto& x : f) x = x-T(1);
        return f;
    }
    V powers(V f,U k) const {
        V r;
        while (k) {
            if (k&1) r = r.empty() ? f : product(r,f);
            k >>= 1;
            if (k) f = square(f);
        }
        return r;
    }
    // sin and cos use the same factorials as exp.
    V factorial_series(const V& f,int parity) const {
        require(f,T(0));
        V c(degree()+1,T(0));
        T t(1);
        for (int i = 0; i <= degree(); ++i) {
            if (i) t = t*T(i).inv();
            if (parity < 0) c[i] = t;
            else if (i%2 == parity) c[i] = i%4 >= 2 ? T(0)-t : t;
        }
        return compose(c,f);
    }

public:
    using Base::size;
    using Base::point;
    using Base::index;
    explicit QuotientSeries(U n_,Conv op = {},int limit = 1<<23)
        : Base(n_), n(n_), conv(std::move(op)) {
        if constexpr (!std::is_same_v<Conv,std::nullptr_t>) {
            int m = size();
            while (U(m)*m > n) --m;
            grid.emplace(n,m,size()-m,limit);
        }
    }
    int degree() const { return int(std::bit_width(n))-1; }
    V zero() const { return V(size(),T(0)); }
    V one() const { return V(size(),T(1)); }
    V product(const V& f,const V& g) const { return run_series<false,false>(f,g,T(1)); }
    V square(const V& f) const { return product(f,f); }
    V solve_left(const V& f,const V& h,const T& unit) const {
        return run_series<true,false>(f,h,unit);
    }
    V solve_right(const V& f,const V& h,const T& unit) const {
        return run_series<true,true>(f,h,unit);
    }
    V inverse(const V& f,const T& unit) const { return solve_left(f,one(),unit); }
    V solve_left(const V& f,const V& h) const { return solve_left(f,h,leading_inverse(f)); }
    V solve_right(const V& f,const V& h) const { return solve_right(f,h,leading_inverse(f)); }
    V inverse(const V& f) const { return inverse(f,leading_inverse(f)); }

    template<std::integral I> requires (sizeof(I) <= sizeof(U))
    V pow(const V& f,I k) const {
        check(f);
        if constexpr (std::signed_integral<I>) {
            if (k < 0) {
                if constexpr (requires { f[0].inv(); }) return powers(inverse(f),U(0)-U(k));
                else throw std::invalid_argument("QuotientSeries: negative power needs inv()");
            }
        }
        if (U(k) > U(degree()) && f[0] == T(0)) return zero();
        if (k == 0) return one();
        return powers(f,U(k));
    }

    // Left coefficients: sum c[i]*f^i. Since f(1)=0, f^(degree()+1)=0.
    V compose(const V& c,const V& f) const {
        require(f,T(0));
        int len = int(std::min(c.size(),std::size_t(degree()+1)));
        while (len && c[len-1] == T(0)) --len;
        if (!len) return zero();
        if (len == 1) return V(size(),c[0]);
        int b = 2;
        while (b*b < len) ++b;
        std::vector<V> p{one(),f};
        for (int i = 2; i <= b && i < len; ++i) p.push_back(product(p.back(),f));
        V r;
        for (int k = (len-1)/b*b; k >= 0; k -= b) {
            if (r.empty()) r = zero();
            else r = product(r,p[b]);
            for (int j = 0; j < b && k+j < len; ++j) {
                if (c[k+j] == T(0)) continue;
                for (int t = 0; t < size(); ++t) r[t] = r[t]+c[k+j]*p[j][t];
            }
        }
        return r;
    }

    V exp(const V& f) const { return factorial_series(f,-1); }
    V sin(const V& f) const { return factorial_series(f,1); }
    V cos(const V& f) const { return factorial_series(f,0); }
    V log(const V& f) const {
        V x = without_one(f), c(degree()+1,T(0));
        for (int i = 1; i <= degree(); ++i) {
            T u = T(i).inv();
            c[i] = i%2 ? u : T(0)-u;
        }
        return compose(c,x);
    }
    // Generalized binomial series. alpha must be central.
    V pow_unit(const V& f,const T& alpha) const {
        V x = without_one(f), c(degree()+1,T(1));
        for (int i = 1; i <= degree(); ++i)
            c[i] = c[i-1]*(alpha-T(i-1))*T(i).inv();
        return compose(c,x);
    }
    V sqrt(const V& f) const { return pow_unit(f,T(2).inv()); }
    V root(const V& f,const T& k) const {
        if (k == T(0)) throw std::domain_error("QuotientSeries: zero root degree");
        return pow_unit(f,k.inv());
    }

    // 1+f+...+f^(k-1), with no division or invertibility assumptions.
    V geometric_sum(const V& f,U k) const {
        check(f);
        if (!k) return zero();
        if (f[0] == T(0))
            return compose(V(std::min<U>(k,degree()+1),T(1)),f);
        V p = f, r = one();
        for (int i = int(std::bit_width(k))-2; i >= 0; --i) {
            V z = product(p,r);
            for (int j = 0; j < size(); ++j) r[j] = r[j]+z[j];
            if (i || ((k>>i)&1)) p = square(p);
            if ((k>>i)&1) {
                for (int j = 0; j < size(); ++j) r[j] = r[j]+p[j];
                if (i) p = product(p,f);
            }
        }
        return r;
    }
};

using QuotientSeries998 = QuotientSeries<daily::ntt998::mint,quotient_detail::Ntt998>;
} // namespace eez::fast
