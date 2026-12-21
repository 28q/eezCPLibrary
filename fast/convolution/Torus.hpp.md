---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/torus.cpp
    title: tests/torus.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-multivariate-convolution-cyclic.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-multivariate-convolution-cyclic.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/Torus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Torus.hpp
  bundledCode: "#line 2 \"fast/convolution/Torus.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/Torus.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <climits>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\n// Translation-invariant operators on a product of cyclic groups\
    \ over F_p.\n// First axis fastest. Each axis length must divide p-1. Positive\
    \ forward DFT.\nclass Torus {\n    using U = std::uint32_t;\n    using W = std::uint64_t;\n\
    public:\n    using Vec = std::vector<U>;\n    struct Solution {\n        int rank;\n\
    \        int obstruction; // -1 or the first inconsistent frequency\n        Vec\
    \ values;      // particular solution (free frequencies 0), else empty\n    };\n\
    private:\n    static constexpr U P = 998244353, Q = 1004535809, R = 469762049;\n\
    \    static constexpr int direct = 64, limit = 1 << 20;\n    static constexpr\
    \ U powmod(U a, W k, U p) {\n        U b = 1;\n        for (; k; k >>= 1, a =\
    \ W(a) * a % p)\n            if (k & 1) b = W(b) * a % p;\n        return b;\n\
    \    }\n\n    static U generator(U p) {\n        if (p < 2 || p > INT_MAX) throw\
    \ std::invalid_argument(\"Torus: prime\");\n        U n = p - 1;\n        Vec\
    \ factors;\n        for (U d = 2; W(d) * d <= p; ++d) {\n            if (p % d\
    \ == 0) throw std::invalid_argument(\"Torus: composite\");\n            if (n\
    \ % d == 0) {\n                factors.push_back(d);\n                do n /=\
    \ d; while (n % d == 0);\n            }\n        }\n        if (n > 1) factors.push_back(n);\n\
    \        for (U g = 1;; ++g) {\n            bool good = true;\n            for\
    \ (U d : factors)\n                if (powmod(g, (p - 1) / d, p) == 1) { good\
    \ = false; break; }\n            if (good) return g;\n        }\n    }\n\n   \
    \ // DIF forward, DIT inverse; the shared scrambled order is internal.\n    template<U\
    \ M, bool inverse = false>\n    static void ntt(Vec& a) {\n        int n = int(a.size());\n\
    \        for (int h = inverse ? 1 : n / 2; h > 0 && h < n; h = inverse ? 2*h :\
    \ h/2) {\n            U e = (M - 1) / (2*h);\n            U step = powmod(3, inverse\
    \ ? M - 1 - e : e, M);\n            for (int i = 0; i < n; i += 2*h) {\n     \
    \           U w = 1;\n                for (int j = i; j < i + h; ++j) {\n    \
    \                U x = a[j], y = a[j+h];\n                    if constexpr (inverse)\
    \ y = W(y) * w % M;\n                    U add = x + y, sub = x + M - y;\n   \
    \                 a[j] = add >= M ? add - M : add;\n                    if (sub\
    \ >= M) sub -= M;\n                    a[j+h] = inverse ? sub : U(W(sub) * w %\
    \ M);\n                    w = W(w) * step % M;\n                }\n         \
    \   }\n        }\n        if constexpr (inverse) {\n            U scale = powmod(n,\
    \ M - 2, M);\n            for (U& x : a) x = W(x) * scale % M;\n        }\n  \
    \  }\n    template<U M>\n    static Vec prepare(Vec a) {\n        for (U& x :\
    \ a) x %= M;\n        ntt<M>(a);\n        return a;\n    }\n    template<U M>\n\
    \    static void convolve(const Vec& a, const Vec& spectrum, Vec& out) {\n   \
    \     out.resize(spectrum.size());\n        for (int i = 0; i < int(a.size());\
    \ ++i) out[i] = a[i] % M;\n        std::fill(out.begin() + a.size(), out.end(),\
    \ 0);\n        ntt<M>(out);\n        for (int i = 0; i < int(out.size()); ++i)\
    \ out[i] = W(out[i]) * spectrum[i] % M;\n        ntt<M,true>(out);\n    }\n\n\
    \    // d*(p-1)^2 < P*Q*R. Reconstruct before reducing modulo the user's prime.\n\
    \    static U recover(U x, U y, U z, U p) {\n        constexpr U qi = powmod(P,\
    \ Q-2, Q);\n        constexpr W pq = W(P)*Q;\n        constexpr U ri = powmod(pq\
    \ % R, R-2, R);\n        W lo = x + W(P) * (W(y + Q - x) * qi % Q);\n        W\
    \ hi = (z + R - lo % R) * ri % R;\n        return (lo % p + (pq % p) * hi) % p;\n\
    \    }\n\n    struct Axis {\n        int d, stride;\n        Vec small, pre, post,\
    \ twiddle, rev;\n        std::array<Vec,3> kernel;\n        Axis(int length, int\
    \ s, U root, U p) : d(length), stride(s) {\n            if (std::has_single_bit(U(d)))\
    \ {\n                twiddle.resize(d);\n                rev.resize(d);\n    \
    \            for (int i = 1; i < d; ++i)\n                    rev[i] = (rev[i\
    \ / 2] >> 1) | ((i & 1) ? d/2 : 0);\n                for (int h = 1; h < d; h\
    \ *= 2) {\n                    U step = powmod(root, d/(2*h), p);\n          \
    \          twiddle[h] = 1;\n                    for (int j = h+1; j < 2*h; ++j)\n\
    \                        twiddle[j] = W(twiddle[j-1])*step % p;\n            \
    \    }\n                return;\n            }\n            if (d <= direct) {\n\
    \                small.resize(d*d);\n                U step = 1;\n           \
    \     for (int j = 0; j < d; ++j) {\n                    U a = 1;\n          \
    \          for (int i = 0; i < d; ++i) {\n                        small[j*d+i]\
    \ = a;\n                        a = W(a)*step % p;\n                    }\n  \
    \                  step = W(step)*root % p;\n                }\n             \
    \   return;\n            }\n            // ij = C(i,2) + C(j+1,2) - C(j-i+1,2),\
    \ including even d.\n            pre.resize(d);\n            post.resize(d);\n\
    \            int len = int(std::bit_ceil(U(2*d - 1)));\n            Vec k(len);\n\
    \            k[0] = 1;\n            U step = 1, inv = powmod(root, p - 2, p);\n\
    \            U a = 1, b = 1, back = 1;\n            for (int i = 0; i < d; ++i)\
    \ {\n                pre[i] = a;\n                if (i) k[len-i] = b;\n     \
    \           a = W(a)*step % p;\n                b = W(b)*back % p;\n         \
    \       post[i] = a;\n                k[i] = b;\n                step = W(step)*root\
    \ % p;\n                back = W(back)*inv % p;\n            }\n            kernel\
    \ = {prepare<P>(k), prepare<Q>(k), prepare<R>(std::move(k))};\n        }\n\n \
    \       void run(Vec& a, U p, bool inverse) const {\n            Vec x(d), y(d);\n\
    \            std::array<Vec,3> tmp;\n            for (int base = 0; base < int(a.size());\
    \ base += d*stride)\n            for (int t = base; t < base + stride; ++t) {\n\
    \                if (!rev.empty()) {\n                    for (int i = 0; i <\
    \ d; ++i) y[rev[i]] = a[t+i*stride];\n                    for (int h = 1; h <\
    \ d; h *= 2)\n                    for (int i = 0; i < d; i += 2*h)\n         \
    \           for (int j = 0; j < h; ++j) {\n                        U u = y[i+j],\
    \ v = W(y[i+j+h])*twiddle[h+j] % p;\n                        U add = u + v, sub\
    \ = u + p - v;\n                        y[i+j] = add >= p ? add - p : add;\n \
    \                       y[i+j+h] = sub >= p ? sub - p : sub;\n               \
    \     }\n                } else if (d <= direct) {\n                    for (int\
    \ i = 0; i < d; ++i) x[i] = a[t+i*stride];\n                    for (int j = 0;\
    \ j < d; ++j) {\n                        W sum = 0;\n                        for\
    \ (int i = 0; i < d; ++i) {\n                            sum += W(x[i])*small[j*d+i];\n\
    \                            if ((i & 3) == 3) sum %= p;\n                   \
    \     }\n                        y[j] = sum % p;\n                    }\n    \
    \            } else {\n                    for (int i = 0; i < d; ++i) x[i] =\
    \ W(a[t+i*stride])*pre[i] % p;\n                    convolve<P>(x, kernel[0],\
    \ tmp[0]);\n                    convolve<Q>(x, kernel[1], tmp[1]);\n         \
    \           convolve<R>(x, kernel[2], tmp[2]);\n                    for (int j\
    \ = 0; j < d; ++j)\n                        y[j] = W(post[j])*recover(tmp[0][j],\
    \ tmp[1][j], tmp[2][j], p) % p;\n                }\n                for (int j\
    \ = 0; j < d; ++j)\n                    a[t+j*stride] = y[inverse && j ? d-j :\
    \ j];\n            }\n        }\n    };\n\n    U p_, scale_;\n    int n_ = 1;\n\
    \    std::vector<Axis> axes_;\n\n    void check(const Vec& a) const {\n      \
    \  if (a.size() != std::size_t(n_)) throw std::invalid_argument(\"Torus: volume\"\
    );\n        for (U x : a) if (x >= p_) throw std::invalid_argument(\"Torus: residue\"\
    );\n    }\n\npublic:\n    Torus(U p, const std::vector<int>& dims) : p_(p) {\n\
    \        U g = generator(p);\n        for (int d : dims) {\n            if (d\
    \ <= 0 || (p-1) % d) throw std::invalid_argument(\"Torus: axis\");\n         \
    \   if (d > limit/n_) throw std::length_error(\"Torus: volume\");\n          \
    \  n_ *= d;\n        }\n        int s = 1;\n        for (int d : dims) if (d >\
    \ 1) {\n            axes_.emplace_back(d, s, powmod(g, (p-1)/d, p), p);\n    \
    \        s *= d;\n        }\n        scale_ = powmod(n_, p-2, p);\n    }\n\n \
    \   Vec forward(Vec a) const {\n        check(a);\n        for (const Axis& axis\
    \ : axes_) axis.run(a, p_, false);\n        return a;\n    }\n    Vec inverse(Vec\
    \ a) const {\n        check(a);\n        for (const Axis& axis : axes_) axis.run(a,\
    \ p_, true);\n        for (U& x : a) x = W(x)*scale_ % p_;\n        return a;\n\
    \    }\n    Vec multiply(Vec a, Vec b) const {\n        a = forward(std::move(a));\n\
    \        b = forward(std::move(b));\n        for (int i = 0; i < n_; ++i) a[i]\
    \ = W(a[i])*b[i] % p_;\n        return inverse(std::move(a));\n    }\n    Vec\
    \ power(Vec kernel, W k) const {\n        kernel = forward(std::move(kernel));\n\
    \        for (U& x : kernel) x = powmod(x, k, p_);\n        return inverse(std::move(kernel));\n\
    \    }\n    Solution solve(Vec kernel, Vec rhs) const {\n        kernel = forward(std::move(kernel));\n\
    \        rhs = forward(std::move(rhs));\n        int rank = 0, bad = -1;\n   \
    \     for (int i = 0; i < n_; ++i) {\n            if (kernel[i]) {\n         \
    \       ++rank;\n                rhs[i] = W(rhs[i])*powmod(kernel[i], p_-2, p_)\
    \ % p_;\n            } else if (rhs[i] && bad < 0) bad = i;\n        }\n     \
    \   if (bad >= 0) return {rank, bad, {}};\n        return {rank, -1, inverse(std::move(rhs))};\n\
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Torus.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/Torus.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#include <climits>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\n// Translation-invariant operators on a product of cyclic groups\
    \ over F_p.\n// First axis fastest. Each axis length must divide p-1. Positive\
    \ forward DFT.\nclass Torus {\n    using U = std::uint32_t;\n    using W = std::uint64_t;\n\
    public:\n    using Vec = std::vector<U>;\n    struct Solution {\n        int rank;\n\
    \        int obstruction; // -1 or the first inconsistent frequency\n        Vec\
    \ values;      // particular solution (free frequencies 0), else empty\n    };\n\
    private:\n    static constexpr U P = 998244353, Q = 1004535809, R = 469762049;\n\
    \    static constexpr int direct = 64, limit = 1 << 20;\n    static constexpr\
    \ U powmod(U a, W k, U p) {\n        U b = 1;\n        for (; k; k >>= 1, a =\
    \ W(a) * a % p)\n            if (k & 1) b = W(b) * a % p;\n        return b;\n\
    \    }\n\n    static U generator(U p) {\n        if (p < 2 || p > INT_MAX) throw\
    \ std::invalid_argument(\"Torus: prime\");\n        U n = p - 1;\n        Vec\
    \ factors;\n        for (U d = 2; W(d) * d <= p; ++d) {\n            if (p % d\
    \ == 0) throw std::invalid_argument(\"Torus: composite\");\n            if (n\
    \ % d == 0) {\n                factors.push_back(d);\n                do n /=\
    \ d; while (n % d == 0);\n            }\n        }\n        if (n > 1) factors.push_back(n);\n\
    \        for (U g = 1;; ++g) {\n            bool good = true;\n            for\
    \ (U d : factors)\n                if (powmod(g, (p - 1) / d, p) == 1) { good\
    \ = false; break; }\n            if (good) return g;\n        }\n    }\n\n   \
    \ // DIF forward, DIT inverse; the shared scrambled order is internal.\n    template<U\
    \ M, bool inverse = false>\n    static void ntt(Vec& a) {\n        int n = int(a.size());\n\
    \        for (int h = inverse ? 1 : n / 2; h > 0 && h < n; h = inverse ? 2*h :\
    \ h/2) {\n            U e = (M - 1) / (2*h);\n            U step = powmod(3, inverse\
    \ ? M - 1 - e : e, M);\n            for (int i = 0; i < n; i += 2*h) {\n     \
    \           U w = 1;\n                for (int j = i; j < i + h; ++j) {\n    \
    \                U x = a[j], y = a[j+h];\n                    if constexpr (inverse)\
    \ y = W(y) * w % M;\n                    U add = x + y, sub = x + M - y;\n   \
    \                 a[j] = add >= M ? add - M : add;\n                    if (sub\
    \ >= M) sub -= M;\n                    a[j+h] = inverse ? sub : U(W(sub) * w %\
    \ M);\n                    w = W(w) * step % M;\n                }\n         \
    \   }\n        }\n        if constexpr (inverse) {\n            U scale = powmod(n,\
    \ M - 2, M);\n            for (U& x : a) x = W(x) * scale % M;\n        }\n  \
    \  }\n    template<U M>\n    static Vec prepare(Vec a) {\n        for (U& x :\
    \ a) x %= M;\n        ntt<M>(a);\n        return a;\n    }\n    template<U M>\n\
    \    static void convolve(const Vec& a, const Vec& spectrum, Vec& out) {\n   \
    \     out.resize(spectrum.size());\n        for (int i = 0; i < int(a.size());\
    \ ++i) out[i] = a[i] % M;\n        std::fill(out.begin() + a.size(), out.end(),\
    \ 0);\n        ntt<M>(out);\n        for (int i = 0; i < int(out.size()); ++i)\
    \ out[i] = W(out[i]) * spectrum[i] % M;\n        ntt<M,true>(out);\n    }\n\n\
    \    // d*(p-1)^2 < P*Q*R. Reconstruct before reducing modulo the user's prime.\n\
    \    static U recover(U x, U y, U z, U p) {\n        constexpr U qi = powmod(P,\
    \ Q-2, Q);\n        constexpr W pq = W(P)*Q;\n        constexpr U ri = powmod(pq\
    \ % R, R-2, R);\n        W lo = x + W(P) * (W(y + Q - x) * qi % Q);\n        W\
    \ hi = (z + R - lo % R) * ri % R;\n        return (lo % p + (pq % p) * hi) % p;\n\
    \    }\n\n    struct Axis {\n        int d, stride;\n        Vec small, pre, post,\
    \ twiddle, rev;\n        std::array<Vec,3> kernel;\n        Axis(int length, int\
    \ s, U root, U p) : d(length), stride(s) {\n            if (std::has_single_bit(U(d)))\
    \ {\n                twiddle.resize(d);\n                rev.resize(d);\n    \
    \            for (int i = 1; i < d; ++i)\n                    rev[i] = (rev[i\
    \ / 2] >> 1) | ((i & 1) ? d/2 : 0);\n                for (int h = 1; h < d; h\
    \ *= 2) {\n                    U step = powmod(root, d/(2*h), p);\n          \
    \          twiddle[h] = 1;\n                    for (int j = h+1; j < 2*h; ++j)\n\
    \                        twiddle[j] = W(twiddle[j-1])*step % p;\n            \
    \    }\n                return;\n            }\n            if (d <= direct) {\n\
    \                small.resize(d*d);\n                U step = 1;\n           \
    \     for (int j = 0; j < d; ++j) {\n                    U a = 1;\n          \
    \          for (int i = 0; i < d; ++i) {\n                        small[j*d+i]\
    \ = a;\n                        a = W(a)*step % p;\n                    }\n  \
    \                  step = W(step)*root % p;\n                }\n             \
    \   return;\n            }\n            // ij = C(i,2) + C(j+1,2) - C(j-i+1,2),\
    \ including even d.\n            pre.resize(d);\n            post.resize(d);\n\
    \            int len = int(std::bit_ceil(U(2*d - 1)));\n            Vec k(len);\n\
    \            k[0] = 1;\n            U step = 1, inv = powmod(root, p - 2, p);\n\
    \            U a = 1, b = 1, back = 1;\n            for (int i = 0; i < d; ++i)\
    \ {\n                pre[i] = a;\n                if (i) k[len-i] = b;\n     \
    \           a = W(a)*step % p;\n                b = W(b)*back % p;\n         \
    \       post[i] = a;\n                k[i] = b;\n                step = W(step)*root\
    \ % p;\n                back = W(back)*inv % p;\n            }\n            kernel\
    \ = {prepare<P>(k), prepare<Q>(k), prepare<R>(std::move(k))};\n        }\n\n \
    \       void run(Vec& a, U p, bool inverse) const {\n            Vec x(d), y(d);\n\
    \            std::array<Vec,3> tmp;\n            for (int base = 0; base < int(a.size());\
    \ base += d*stride)\n            for (int t = base; t < base + stride; ++t) {\n\
    \                if (!rev.empty()) {\n                    for (int i = 0; i <\
    \ d; ++i) y[rev[i]] = a[t+i*stride];\n                    for (int h = 1; h <\
    \ d; h *= 2)\n                    for (int i = 0; i < d; i += 2*h)\n         \
    \           for (int j = 0; j < h; ++j) {\n                        U u = y[i+j],\
    \ v = W(y[i+j+h])*twiddle[h+j] % p;\n                        U add = u + v, sub\
    \ = u + p - v;\n                        y[i+j] = add >= p ? add - p : add;\n \
    \                       y[i+j+h] = sub >= p ? sub - p : sub;\n               \
    \     }\n                } else if (d <= direct) {\n                    for (int\
    \ i = 0; i < d; ++i) x[i] = a[t+i*stride];\n                    for (int j = 0;\
    \ j < d; ++j) {\n                        W sum = 0;\n                        for\
    \ (int i = 0; i < d; ++i) {\n                            sum += W(x[i])*small[j*d+i];\n\
    \                            if ((i & 3) == 3) sum %= p;\n                   \
    \     }\n                        y[j] = sum % p;\n                    }\n    \
    \            } else {\n                    for (int i = 0; i < d; ++i) x[i] =\
    \ W(a[t+i*stride])*pre[i] % p;\n                    convolve<P>(x, kernel[0],\
    \ tmp[0]);\n                    convolve<Q>(x, kernel[1], tmp[1]);\n         \
    \           convolve<R>(x, kernel[2], tmp[2]);\n                    for (int j\
    \ = 0; j < d; ++j)\n                        y[j] = W(post[j])*recover(tmp[0][j],\
    \ tmp[1][j], tmp[2][j], p) % p;\n                }\n                for (int j\
    \ = 0; j < d; ++j)\n                    a[t+j*stride] = y[inverse && j ? d-j :\
    \ j];\n            }\n        }\n    };\n\n    U p_, scale_;\n    int n_ = 1;\n\
    \    std::vector<Axis> axes_;\n\n    void check(const Vec& a) const {\n      \
    \  if (a.size() != std::size_t(n_)) throw std::invalid_argument(\"Torus: volume\"\
    );\n        for (U x : a) if (x >= p_) throw std::invalid_argument(\"Torus: residue\"\
    );\n    }\n\npublic:\n    Torus(U p, const std::vector<int>& dims) : p_(p) {\n\
    \        U g = generator(p);\n        for (int d : dims) {\n            if (d\
    \ <= 0 || (p-1) % d) throw std::invalid_argument(\"Torus: axis\");\n         \
    \   if (d > limit/n_) throw std::length_error(\"Torus: volume\");\n          \
    \  n_ *= d;\n        }\n        int s = 1;\n        for (int d : dims) if (d >\
    \ 1) {\n            axes_.emplace_back(d, s, powmod(g, (p-1)/d, p), p);\n    \
    \        s *= d;\n        }\n        scale_ = powmod(n_, p-2, p);\n    }\n\n \
    \   Vec forward(Vec a) const {\n        check(a);\n        for (const Axis& axis\
    \ : axes_) axis.run(a, p_, false);\n        return a;\n    }\n    Vec inverse(Vec\
    \ a) const {\n        check(a);\n        for (const Axis& axis : axes_) axis.run(a,\
    \ p_, true);\n        for (U& x : a) x = W(x)*scale_ % p_;\n        return a;\n\
    \    }\n    Vec multiply(Vec a, Vec b) const {\n        a = forward(std::move(a));\n\
    \        b = forward(std::move(b));\n        for (int i = 0; i < n_; ++i) a[i]\
    \ = W(a[i])*b[i] % p_;\n        return inverse(std::move(a));\n    }\n    Vec\
    \ power(Vec kernel, W k) const {\n        kernel = forward(std::move(kernel));\n\
    \        for (U& x : kernel) x = powmod(x, k, p_);\n        return inverse(std::move(kernel));\n\
    \    }\n    Solution solve(Vec kernel, Vec rhs) const {\n        kernel = forward(std::move(kernel));\n\
    \        rhs = forward(std::move(rhs));\n        int rank = 0, bad = -1;\n   \
    \     for (int i = 0; i < n_; ++i) {\n            if (kernel[i]) {\n         \
    \       ++rank;\n                rhs[i] = W(rhs[i])*powmod(kernel[i], p_-2, p_)\
    \ % p_;\n            } else if (rhs[i] && bad < 0) bad = i;\n        }\n     \
    \   if (bad >= 0) return {rank, bad, {}};\n        return {rank, -1, inverse(std::move(rhs))};\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/Torus.hpp
  requiredBy:
  - tests/torus.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-multivariate-convolution-cyclic.test.cpp
documentation_of: fast/convolution/Torus.hpp
layout: document
title: "\u76F4\u7A4D\u5DE1\u56DE\u7FA4\u306E\u7573\u307F\u8FBC\u307F\u3068\u7DDA\u5F62\
  \u65B9\u7A0B\u5F0F"
---

有限体上のトーラス（巡回群の直積）上で、巡回畳み込み、繰り返し作用の累乗、逆問題を同じ DFT で処理する。各軸で端をまたいで加算する。通常のゼロ詰め線形畳み込みとは異なる。

## API

- `eez::fast::Torus(std::uint32_t p, const std::vector<int>& dims)`：$2\le p\le\texttt{INT_MAX}$ の素数、全ての軸長 $d_i\ge1$ は $p-1$ の約数、セル数 $N=\prod_i d_i\le2^{20}$。軸 0 が最も速く変化（位置 $x_0+d_0(x_1+d_1(\ldots))$）。空軸列・全軸 1 は 1 セル。
- `Vec = std::vector<std::uint32_t>` は $N$ 個の正規化済み剰余 $[0,p)$。素数・軸長・配列長・値域の違反には `std::invalid_argument`、容積超過は `std::length_error`。
- `forward(a)`、`inverse(a)`：正指数を順変換とする相互逆変換。軸 $d$ の根は $g^{(p-1)/d}$、$g$ は最小の正の原始元（$p=2$ では 1）。逆変換は指数の符号を反転し、全体を $N^{-1}$ 倍。
- `multiply(a,b)`：群の座標ごとの加算について $c_x=\sum_y a_y b_{x-y}$。
- `power(kernel,k)`：畳み込み $k$ 乗、$k$ は `std::uint64_t`、0 乗は原点に 1 の単位元。
- `solve(kernel,rhs)`：`kernel * x = rhs` を解く。 `Solution{rank,obstruction,values}`。 `rank` は作用の階数。可解なら `obstruction == -1` かつ自由な周波数を 0 に固定した特解。不可解なら `values` は空で、`obstruction` は `forward(kernel)[j]==0` かつ `forward(rhs)[j]!=0` となる最初の周波数の平坦化 ID。

```cpp
#include "fast/convolution/Torus.hpp"
#include <cassert>

int main() {
    eez::fast::Torus t(5, {2});
    assert((t.multiply({1,2}, {3,4}) == eez::fast::Torus::Vec{1,0}));
    auto z = t.solve({1,4}, {2,3});
    assert(z.rank == 1 && z.obstruction == -1);
    assert((t.multiply({1,4}, z.values) == eez::fast::Torus::Vec{2,3}));
    auto b = t.solve({1,4}, {1,0});
    assert(b.rank == 1 && b.obstruction == 0 && b.values.empty());
}
```

## 原理と計算量

試し割りで素数性と $p-1$ の相異なる素因数を求め、候補を昇順に調べる。各素因数 $q$ に対し $g^{(p-1)/q}\ne1$ のときに限り位数が $p-1$。試し割りは $O(\sqrt p)$、調べた原始元候補 1 個につき最大 $O(\omega(p-1)\log p)$ 回の剰余演算。軸ごとの DFT を各直線に適用すると全群の DFT になり、畳み込みが成分ごとの積に対角化される。非零スペクトルの個数が階数であり、零スペクトル位置だけが自由変数・整合条件になる。

2 冪の軸はビット反転と radix-2 DIT、残る長さ 64 以下の軸は直接 DFT、それより長い軸は Bluestein 法。整数の二項式で $ij=\binom i2+\binom{j+1}2-\binom{j-i+1}2$ と分離するので、偶数長でも原始根の平方根や「半分の指数」への除算は不要。前後の chirp を掛け、畳み込みは長さの 2 倍程度に詰めて 3 素数の NTT で求める。各出力係数の整数和は高々 $2^{20}(p-1)^2<PQR$（$P=998244353,Q=1004535809,R=469762049$）。従って 3 剰余から一意に復元して法 $p$ に還元できる。

1 回の変換時間は $O(N(1+\sum_i c_i))$。長さ 1 を除き、2 冪または Bluestein の軸は $c_i=\log d_i$、直接 DFT の軸は $c_i=d_i$。軸の表作成は直接の場合 $O(d_i^2)$、Bluestein では $O(d_i\log d_i)$、2 冪なら $O(d_i+\log d_i\log p)$（他に軸根の計算）。表・作業領域は合わせて $O(N)$（直接用の表は $d_i\le64$）。 `multiply` は変換 3 回、`power` は変換 2 回＋ $O(N\log k)$、`solve` は最大 3 回＋ $O(N\log p)$。

## 検証・計測

Library Checker の Multivariate Convolution Cyclic を公式 24 ケースでローカル照合（積のみ）。変換・累乗・階数・特解・不整合の周波数は、直接和・連立方程式・閉形式などで独立に確認。オンライン提出はしていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。998244353 の形 (119,7) で 8 積が約 9.21 ms（前処理 1.08 ms）対、直接和 77.1 ms。形 (7,17,1024) の 2 積は 28.6 ms、全軸を従来の経路で処理すると 422 ms。2 冪の 65,536 要素で 3 積は約 15.4 ms、比較した専用の 998244353 巡回 NTT は 32.7 ms（特定環境・実装の比較）。一方、6 要素で 2,000 セットの構築＋積は 1.35 ms 対直接和 0.95 ms。長さ 69,632 で片方の非零が 4 個だけなら 3 積で約 0.95 s、疎な直接和は約 0.011 s。大規模の密な一般形状については出力係数の標本を直接照合した。
