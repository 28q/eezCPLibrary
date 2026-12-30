#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/HarmonicNumber.hpp
// https://28q.github.io/eezCPLibrary/fast/math/HarmonicNumber.hpp.html
#include "../../daily/convolution/ArbitraryModConvolution.hpp"
#include "../../daily/fps/ConsecutiveSampleShift.hpp"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// QCFium, https://codeforces.com/blog/entry/160387
// H(n) = 1 + 1/2 + ... + 1/n in F_P, 0 <= n < P.
template<std::uint32_t P = 998244353>
class HarmonicNumber {
    using U = std::uint32_t;
    using W = std::uint64_t;
    using Wide = __uint128_t;
    using F = daily::ModInt<P>;
    using Vec = std::vector<F>;
    static_assert([] {
        for (U i = 2; W(i)*i <= P; ++i) if (P%i == 0) return false;
        return P >= 2;
    }(), "HarmonicNumber requires a prime modulus");

    static constexpr W pp = W(P)*P;
    static constexpr U m = [] {
        U k = 1;
        while (W(k)*k*k < P) k *= 2;
        return k;
    }();
    // No division by m for tiny fields: use a direct prefix table.
    static constexpr bool small = P <= 4096;
    static constexpr U block = [] {
        U b = 1;
        while (W(2*b)*(2*b)*2*m <= P) b *= 2;
        return b;
    }();
    Vec prefix, product, derivative;

    static W pth_power(W x) {
        W y = 1;
        for (U e = P; e; e >>= 1) {
            if (e & 1) y = Wide(y)*x % pp;
            x = Wide(x)*x % pp;
        }
        return y;
    }

    // Return m times the coefficients of the finite logarithm mod x^m-1.
    // Evaluate the numerator at ordinary lifts, divide by P, then invert
    // the DFT over F_P. The inverse transform is intentionally unscaled.
    static Vec via_roots() {
        constexpr F root = [] {
            for (U g = 2; ; ++g) {
                F w = F(g).pow((P-1)/m);
                if (w.pow(m/2) != F(1)) return w;
            }
        }();
        Vec a(m);
        F x = 1;
        for (U i = 0, j = 0; i < m; ++i, x *= root) {
            W u = pth_power(x.value()), v = pth_power((1-x).value());
            a[j] = F(W((Wide(pp)*2 + 1 - u - v)/P));
            U bit = m/2;
            while (j & bit) { j ^= bit; bit >>= 1; }
            j ^= bit;
        }
        for (U len = 2; len <= m; len *= 2) {
            const F step = root.pow(m - m/len);
            for (U i = 0; i < m; i += len) {
                F w = 1;
                for (U j = i; j < i+len/2; ++j, w *= step) {
                    F u = a[j], v = a[j+len/2]*w;
                    a[j] = u+v;
                    a[j+len/2] = u-v;
                }
            }
        }
        return a;
    }

    // For A = L + P*H, only L*L and L*H are needed modulo P^2.
    // Both cyclic products have integer coefficients < m*P^2 < 2^75.
    template<U Q>
    static auto products(const Vec& low, const Vec& high) {
        using T = daily::ModInt<Q>;
        std::vector<T> a(m), b(m);
        for (U i = 0; i < m; ++i) {
            a[i] = low[i].value();
            b[i] = high[i].value();
        }
        using daily::arbitrary_conv_detail::transform;
        transform<Q,false>(a);
        transform<Q,false>(b);
        for (U i = 0; i < m; ++i) { b[i] *= a[i]; a[i] *= a[i]; }
        transform<Q,true>(a);
        transform<Q,true>(b);
        return std::pair{std::move(a),std::move(b)};
    }

    static void square(std::vector<W>& a) {
        using namespace daily::arbitrary_conv_detail;
        Vec low(m), high(m);
        for (U i = 0; i < m; ++i) { low[i] = a[i]%P; high[i] = a[i]/P; }
        const auto [x,xx] = products<p>(low,high);
        const auto [y,yy] = products<q>(low,high);
        const auto [z,zz] = products<r>(low,high);
        static_assert(Wide(pq)*r > Wide(m)*pp);
        const auto crt = [](auto a0, auto a1, auto a2) -> Wide {
            using B = daily::ModInt<q>;
            using C = daily::ModInt<r>;
            constexpr B ib = B(p).pow(q-2);
            constexpr C ic = C(pq).pow(r-2);
            W t = a0.value() + W(p)*((a1-B(a0.value()))*ib).value();
            return t + Wide(pq)*((a2-C(t))*ic).value();
        };
        for (U i = 0; i < m; ++i)
            a[i] = (crt(x[i],y[i],z[i]) + W(2)*P*crt(xx[i],yy[i],zz[i])) % pp;
    }

    static Vec via_squaring() {
        // Left-to-right powering: a set bit multiplies by (1-x).
        std::vector<W> a(m);
        a[0] = 1;
        a[1] = pp-1;
        for (U bit = std::bit_floor(P)/2; bit; bit >>= 1) {
            square(a);
            if (P & bit) {
                W prev = a.back();
                for (auto& v : a) {
                    W next = v >= prev ? v-prev : pp-(prev-v);
                    prev = v;
                    v = next;
                }
            }
        }
        Vec sums(m);
        for (U i = 0; i < m; ++i) {
            Wide v = Wide(pp) + (i == 0) - (i == P%m) - a[i];
            sums[i] = F(m)*F(W(v/P));
        }
        return sums;
    }
    static Vec shift(const Vec& a, F start, U n) {
        return daily::consecutive_sample_shift<F>(
            a,start,n,F(0),F(1),daily::convolution_any_mod<P>,[](F x){ return x.inv(); });
    }

    // Sample f_b(b*x) and f'_b(b*x) for x=0,...,b, where
    // f_b(t) = (t+1)...(t+b). Doubling pairs consecutive samples.
    void build_samples() {
        product = {1,2};
        derivative = {1,1};
        for (U b = 1; b < block; b *= 2) {
            for (Vec* a : {&product,&derivative}) {
                auto more = shift(*a,b+1,3*b+1);
                a->insert(a->end(),more.begin(),more.end());
            }
            for (U i = 0; i <= 2*b; ++i) {
                U j = 2*i;
                derivative[i] = derivative[j]*product[j+1]+product[j]*derivative[j+1];
                product[i] = product[j]*product[j+1];
            }
            product.resize(2*b+1);
            derivative.resize(2*b+1);
        }
    }

    F tail(U l, U r) const {
        if (l == r) return 0;
        F f = 1, g = 0;
        const U chunks = (r-l)/block;
        if (chunks && r-l > 4096) {
            F start = F(l)/block;
            auto a = shift(product,start,chunks);
            auto b = shift(derivative,start,chunks);
            for (U i = 0; i < chunks; ++i) {
                g = g*a[i]+f*b[i];
                f *= a[i];
            }
            l += chunks*block;
        }
        while (l < r) {
            ++l;
            g = g*l+f;
            f *= l;
        }
        return g/f;
    }

public:
    using value_type = F;

    HarmonicNumber() {
        if constexpr (small) {
            prefix.resize(P);
            for (U i = 1; i < P; ++i) prefix[i] = prefix[i-1]+F(i).inv();
        } else {
            Vec sums;
            if constexpr ((P-1)%m == 0) sums = via_roots();
            else sums = via_squaring();
            prefix.resize(m+1);
            for (U j = 0; j < m; ++j)
                prefix[j+1] = prefix[j] + sums[(m-W(P)*j%m)%m];
            build_samples();
        }
    }

    F operator()(W n) const {
        if (n >= P) throw std::out_of_range("harmonic number requires n < P");
        if constexpr (small) return prefix[n];
        const U j = n*m/P;
        const U l = W(j)*P/m, r = std::min<W>(P-1,W(j+1)*P/m);
        if (n-l <= r-n) return prefix[j] + tail(l,n);
        return prefix[j+1] - tail(n,r);
    }

    // Sum of 1/i over [l,r), with 1 <= l <= r <= P.
    F sum(W l, W r) const {
        if (!l || l > r || r > P) throw std::out_of_range("invalid reciprocal interval");
        if (l == r) return 0;
        if (r-l <= 4096) return tail(l-1,r-1);
        return (*this)(r-1)-(*this)(l-1);
    }
};

template<std::uint32_t P = 998244353>
daily::ModInt<P> harmonic_number(std::uint64_t n) {
    static const HarmonicNumber<P> h;
    return h(n);
}
}  // namespace eez::fast
