#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Torus.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/Torus.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <climits>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Translation-invariant operators on a product of cyclic groups over F_p.
// First axis fastest. Each axis length must divide p-1. Positive forward DFT.
class Torus {
    using U = std::uint32_t;
    using W = std::uint64_t;
public:
    using Vec = std::vector<U>;
    struct Solution {
        int rank;
        int obstruction; // -1 or the first inconsistent frequency
        Vec values;      // particular solution (free frequencies 0), else empty
    };
private:
    static constexpr U P = 998244353, Q = 1004535809, R = 469762049;
    static constexpr int direct = 64, limit = 1 << 20;
    static constexpr U powmod(U a, W k, U p) {
        U b = 1;
        for (; k; k >>= 1, a = W(a) * a % p)
            if (k & 1) b = W(b) * a % p;
        return b;
    }

    static U generator(U p) {
        if (p < 2 || p > INT_MAX) throw std::invalid_argument("Torus: prime");
        U n = p - 1;
        Vec factors;
        for (U d = 2; W(d) * d <= p; ++d) {
            if (p % d == 0) throw std::invalid_argument("Torus: composite");
            if (n % d == 0) {
                factors.push_back(d);
                do n /= d; while (n % d == 0);
            }
        }
        if (n > 1) factors.push_back(n);
        for (U g = 1;; ++g) {
            bool good = true;
            for (U d : factors)
                if (powmod(g, (p - 1) / d, p) == 1) { good = false; break; }
            if (good) return g;
        }
    }

    // DIF forward, DIT inverse; the shared scrambled order is internal.
    template<U M, bool inverse = false>
    static void ntt(Vec& a) {
        int n = int(a.size());
        for (int h = inverse ? 1 : n / 2; h > 0 && h < n; h = inverse ? 2*h : h/2) {
            U e = (M - 1) / (2*h);
            U step = powmod(3, inverse ? M - 1 - e : e, M);
            for (int i = 0; i < n; i += 2*h) {
                U w = 1;
                for (int j = i; j < i + h; ++j) {
                    U x = a[j], y = a[j+h];
                    if constexpr (inverse) y = W(y) * w % M;
                    U add = x + y, sub = x + M - y;
                    a[j] = add >= M ? add - M : add;
                    if (sub >= M) sub -= M;
                    a[j+h] = inverse ? sub : U(W(sub) * w % M);
                    w = W(w) * step % M;
                }
            }
        }
        if constexpr (inverse) {
            U scale = powmod(n, M - 2, M);
            for (U& x : a) x = W(x) * scale % M;
        }
    }
    template<U M>
    static Vec prepare(Vec a) {
        for (U& x : a) x %= M;
        ntt<M>(a);
        return a;
    }
    template<U M>
    static void convolve(const Vec& a, const Vec& spectrum, Vec& out) {
        out.resize(spectrum.size());
        for (int i = 0; i < int(a.size()); ++i) out[i] = a[i] % M;
        std::fill(out.begin() + a.size(), out.end(), 0);
        ntt<M>(out);
        for (int i = 0; i < int(out.size()); ++i) out[i] = W(out[i]) * spectrum[i] % M;
        ntt<M,true>(out);
    }

    // d*(p-1)^2 < P*Q*R. Reconstruct before reducing modulo the user's prime.
    static U recover(U x, U y, U z, U p) {
        constexpr U qi = powmod(P, Q-2, Q);
        constexpr W pq = W(P)*Q;
        constexpr U ri = powmod(pq % R, R-2, R);
        W lo = x + W(P) * (W(y + Q - x) * qi % Q);
        W hi = (z + R - lo % R) * ri % R;
        return (lo % p + (pq % p) * hi) % p;
    }

    struct Axis {
        int d, stride;
        Vec small, pre, post, twiddle, rev;
        std::array<Vec,3> kernel;
        Axis(int length, int s, U root, U p) : d(length), stride(s) {
            if (std::has_single_bit(U(d))) {
                twiddle.resize(d);
                rev.resize(d);
                for (int i = 1; i < d; ++i)
                    rev[i] = (rev[i / 2] >> 1) | ((i & 1) ? d/2 : 0);
                for (int h = 1; h < d; h *= 2) {
                    U step = powmod(root, d/(2*h), p);
                    twiddle[h] = 1;
                    for (int j = h+1; j < 2*h; ++j)
                        twiddle[j] = W(twiddle[j-1])*step % p;
                }
                return;
            }
            if (d <= direct) {
                small.resize(d*d);
                U step = 1;
                for (int j = 0; j < d; ++j) {
                    U a = 1;
                    for (int i = 0; i < d; ++i) {
                        small[j*d+i] = a;
                        a = W(a)*step % p;
                    }
                    step = W(step)*root % p;
                }
                return;
            }
            // ij = C(i,2) + C(j+1,2) - C(j-i+1,2), including even d.
            pre.resize(d);
            post.resize(d);
            int len = int(std::bit_ceil(U(2*d - 1)));
            Vec k(len);
            k[0] = 1;
            U step = 1, inv = powmod(root, p - 2, p);
            U a = 1, b = 1, back = 1;
            for (int i = 0; i < d; ++i) {
                pre[i] = a;
                if (i) k[len-i] = b;
                a = W(a)*step % p;
                b = W(b)*back % p;
                post[i] = a;
                k[i] = b;
                step = W(step)*root % p;
                back = W(back)*inv % p;
            }
            kernel = {prepare<P>(k), prepare<Q>(k), prepare<R>(std::move(k))};
        }

        void run(Vec& a, U p, bool inverse) const {
            Vec x(d), y(d);
            std::array<Vec,3> tmp;
            for (int base = 0; base < int(a.size()); base += d*stride)
            for (int t = base; t < base + stride; ++t) {
                if (!rev.empty()) {
                    for (int i = 0; i < d; ++i) y[rev[i]] = a[t+i*stride];
                    for (int h = 1; h < d; h *= 2)
                    for (int i = 0; i < d; i += 2*h)
                    for (int j = 0; j < h; ++j) {
                        U u = y[i+j], v = W(y[i+j+h])*twiddle[h+j] % p;
                        U add = u + v, sub = u + p - v;
                        y[i+j] = add >= p ? add - p : add;
                        y[i+j+h] = sub >= p ? sub - p : sub;
                    }
                } else if (d <= direct) {
                    for (int i = 0; i < d; ++i) x[i] = a[t+i*stride];
                    for (int j = 0; j < d; ++j) {
                        W sum = 0;
                        for (int i = 0; i < d; ++i) {
                            sum += W(x[i])*small[j*d+i];
                            if ((i & 3) == 3) sum %= p;
                        }
                        y[j] = sum % p;
                    }
                } else {
                    for (int i = 0; i < d; ++i) x[i] = W(a[t+i*stride])*pre[i] % p;
                    convolve<P>(x, kernel[0], tmp[0]);
                    convolve<Q>(x, kernel[1], tmp[1]);
                    convolve<R>(x, kernel[2], tmp[2]);
                    for (int j = 0; j < d; ++j)
                        y[j] = W(post[j])*recover(tmp[0][j], tmp[1][j], tmp[2][j], p) % p;
                }
                for (int j = 0; j < d; ++j)
                    a[t+j*stride] = y[inverse && j ? d-j : j];
            }
        }
    };

    U p_, scale_;
    int n_ = 1;
    std::vector<Axis> axes_;

    void check(const Vec& a) const {
        if (a.size() != std::size_t(n_)) throw std::invalid_argument("Torus: volume");
        for (U x : a) if (x >= p_) throw std::invalid_argument("Torus: residue");
    }

public:
    Torus(U p, const std::vector<int>& dims) : p_(p) {
        U g = generator(p);
        for (int d : dims) {
            if (d <= 0 || (p-1) % d) throw std::invalid_argument("Torus: axis");
            if (d > limit/n_) throw std::length_error("Torus: volume");
            n_ *= d;
        }
        int s = 1;
        for (int d : dims) if (d > 1) {
            axes_.emplace_back(d, s, powmod(g, (p-1)/d, p), p);
            s *= d;
        }
        scale_ = powmod(n_, p-2, p);
    }

    Vec forward(Vec a) const {
        check(a);
        for (const Axis& axis : axes_) axis.run(a, p_, false);
        return a;
    }
    Vec inverse(Vec a) const {
        check(a);
        for (const Axis& axis : axes_) axis.run(a, p_, true);
        for (U& x : a) x = W(x)*scale_ % p_;
        return a;
    }
    Vec multiply(Vec a, Vec b) const {
        a = forward(std::move(a));
        b = forward(std::move(b));
        for (int i = 0; i < n_; ++i) a[i] = W(a[i])*b[i] % p_;
        return inverse(std::move(a));
    }
    Vec power(Vec kernel, W k) const {
        kernel = forward(std::move(kernel));
        for (U& x : kernel) x = powmod(x, k, p_);
        return inverse(std::move(kernel));
    }
    Solution solve(Vec kernel, Vec rhs) const {
        kernel = forward(std::move(kernel));
        rhs = forward(std::move(rhs));
        int rank = 0, bad = -1;
        for (int i = 0; i < n_; ++i) {
            if (kernel[i]) {
                ++rank;
                rhs[i] = W(rhs[i])*powmod(kernel[i], p_-2, p_) % p_;
            } else if (rhs[i] && bad < 0) bad = i;
        }
        if (bad >= 0) return {rank, bad, {}};
        return {rank, -1, inverse(std::move(rhs))};
    }
};
} // namespace eez::fast
