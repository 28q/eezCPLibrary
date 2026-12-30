#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientAlgebra.hpp
// https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::fast {

// Prefix tables indexed by the increasing distinct positive quotients of n.
// Multiplication is Dirichlet convolution, not entrywise multiplication.
// The coefficient ring may be noncommutative.
template<class T>
class QuotientAlgebra {
    using U = std::uint64_t;
    using Vec = std::vector<T>;
    U n_;
    int low_, high_;
    std::vector<U> reciprocal_;

    void check(const Vec& a) const {
        if (a.size() != std::size_t(size()))
            throw std::invalid_argument("QuotientAlgebra: shape");
    }
    template<bool Reverse>
    static T mul(const T& a,const T& b) {
        if constexpr (Reverse) return b*a;
        else return a*b;
    }
protected:
    // g is either the other operand or the output currently being solved.
    template<bool Solve, bool Reverse, class SmallProduct = std::nullptr_t>
    Vec run(const Vec& f,const Vec& rhs,const T& unit,SmallProduct small = nullptr) const {
        check(f);
        check(rhs);
        if constexpr (Solve) {
            if (!(unit*f[0] == T(1)) || !(f[0]*unit == T(1)))
                throw std::invalid_argument("QuotientAlgebra: inverse");
        }
        Vec a(low_+1,T(0)), b(low_+1,T(0)), out(size(),T(0));
        for (int i = 1; i <= low_; ++i) {
            a[i] = i == 1 ? f[0] : f[i-1]-f[i-2];
            b[i] = i == 1 ? rhs[0] : rhs[i-1]-rhs[i-2];
        }
        // Sieve small coefficients. For division, b[i] first holds
        // the unaccounted part of the right hand side, then becomes g(i).
        for (int i = 1; i <= low_; ++i) {
            int end = low_/i;
            if constexpr (Solve) {
                b[i] = mul<Reverse>(unit,b[i]);
                out[i-1] = b[i];
                for (int j = 2; j <= end; ++j)
                    b[i*j] = b[i*j]-mul<Reverse>(a[j],b[i]);
            } else {
                for (int j = 1; j <= end; ++j)
                    out[i*j-1] = out[i*j-1]+a[j]*b[i];
            }
        }
        for (int i = 1; i < low_; ++i) out[i] = out[i]+out[i-1];

        const Vec& g = Solve ? out : rhs;
        if constexpr (!std::is_same_v<SmallProduct,std::nullptr_t>) {
            // small supplies the i,j <= low_ rectangle at all remaining points.
            if constexpr (Reverse) small(b,a,out);
            else small(a,b,out);
            for (int d = high_; d > 0; --d) {
                int row = size()-d;
                // At most one index can exceed low_. Isolate a[1]*g[row].
                T z = out[row]+mul<Reverse>(f[row]-f[low_-1],b[1])
                              -mul<Reverse>(a[1],g[low_-1]);
                for (int i = 2; i <= high_/d; ++i) {
                    int j = size()-i*d;
                    z = z+mul<Reverse>(a[i],g[j]-g[low_-1])
                         +mul<Reverse>(f[j]-f[low_-1],b[i]);
                }
                if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);
                else out[row] = z+a[1]*g[row];
            }
            return out;
        }
        int root = 1;
        for (int d = high_; d > 0; --d) {
            U x = n_/d;
            while (U(root+1)*(root+1) <= x) ++root;
            int row = size()-d;
            // Hyperbola split at floor(sqrt(x)); keep the term
            // f(1)*G(x) separate, since G(x) may still be unknown.
            T z = mul<Reverse>(f[row],b[1])-mul<Reverse>(f[root-1],g[root-1]);
            int split = high_/d;
            for (int i = 2; i <= split; ++i) {
                int j = size()-i*d;
                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);
            }
            for (int i = split+1; i <= root; ++i) {
                // x*i < 2^63, so the rounded-up reciprocal is exact here.
                int j = int((__uint128_t(x)*reciprocal_[i])>>64)-1;
                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);
            }
            if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);
            else out[row] = z+a[1]*g[row];
        }
        return out;
    }

public:
    explicit QuotientAlgebra(U n) : n_(n), low_(1) {
        if (!n) throw std::invalid_argument("QuotientAlgebra: zero");
        if (n >= (U(1)<<42)) throw std::length_error("QuotientAlgebra: size");
        while (U(low_+1)*(low_+1) <= n) ++low_;
        high_ = int(n/(low_+1));
        reciprocal_.resize(low_+1);
        for (int i = 2; i <= low_; ++i) reciprocal_[i] = ~U(0)/i+1;
    }

    int size() const { return low_+high_; }
    U point(int i) const {
        if (i < 0 || i >= size()) throw std::out_of_range("QuotientAlgebra: index");
        return i < low_ ? U(i+1) : n_/(size()-i);
    }
    int index(U x) const {
        if (x > 0 && x <= U(low_)) return int(x)-1;
        if (x > U(low_) && x <= n_) {
            U d = n_/x;
            if (n_/d == x) return size()-int(d);
        }
        throw std::out_of_range("QuotientAlgebra: not a quotient");
    }

    Vec product(const Vec& f,const Vec& g) const {
        return run<false,false>(f,g,T(1));
    }
    // Return g such that f*g=h. Supply the two-sided inverse of f(1).
    Vec solve_left(const Vec& f,const Vec& h,const T& unit) const {
        return run<true,false>(f,h,unit);
    }
    // Return g such that g*f=h.
    Vec solve_right(const Vec& f,const Vec& h,const T& unit) const {
        return run<true,true>(f,h,unit);
    }
    Vec inverse(const Vec& f,const T& unit) const {
        return solve_left(f,Vec(size(),T(1)),unit);
    }
};
} // namespace eez::fast
