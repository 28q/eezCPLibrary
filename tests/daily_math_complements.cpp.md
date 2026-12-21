---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/dp/LinearRecurrence.hpp
    title: "\u7DDA\u5F62\u6F38\u5316\u5F0F\u306E\u7B2C n \u9805\uFF08\u534A\u74B0\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/fps998.hpp
    title: "FPS \u9006\u5143\u3068\u7DDA\u5F62\u6F38\u5316\u5F0F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/math/BatchInverse.hpp
    title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/math/LagrangeInterpolation.hpp
    title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\
      \u4E0A\u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
  - icon: ':heavy_check_mark:'
    path: daily/math/SegmentedPrimeSieve.hpp
    title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\
      \u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/BatchInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html\n\
    \n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\nnamespace\
    \ batch_inverse_detail {\ntemplate<class T>\nT inverse_of(const T& x) {\n    if\
    \ constexpr (requires { x.inv(); }) return x.inv();\n    else return T{1} / x;\n\
    }\n}  // namespace batch_inverse_detail\n\n// Entries equal to zero stay zero.\
    \ The other entries must be units.\ntemplate<class Seq>\nauto batch_inverse(const\
    \ Seq& a) {\n    using T = typename Seq::value_type;\n    const std::size_t n\
    \ = a.size();\n    std::vector<T> out(n);\n    T product{1};\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] == T{}) continue;\n        out[i] = product;\n\
    \        product = product * a[i];\n    }\n    product = batch_inverse_detail::inverse_of(product);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto j = i - 1;\n  \
    \      if (a[j] == T{}) continue;\n        out[j] = out[j] * product;\n      \
    \  product = product * a[j];\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/LagrangeInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html\n\
    \n#line 6 \"daily/math/LagrangeInterpolation.hpp\"\n#include <stdexcept>\n#include\
    \ <utility>\n#line 9 \"daily/math/LagrangeInterpolation.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass LagrangeInterpolation {\n    std::vector<T> x_,\
    \ weighted_;\npublic:\n    LagrangeInterpolation(std::vector<T> x, std::vector<T>\
    \ y)\n        : x_(std::move(x)), weighted_(std::move(y)) {\n        const auto\
    \ n = x_.size();\n        if (weighted_.size() != n) throw std::invalid_argument(\"\
    sample size mismatch\");\n        std::vector<T> denom(n, T{1});\n        for\
    \ (std::size_t i = 0; i < n; ++i) {\n            for (std::size_t j = 0; j < i;\
    \ ++j) {\n                const T d = x_[i] - x_[j];\n                if (d ==\
    \ T{}) throw std::invalid_argument(\"duplicate interpolation nodes\");\n     \
    \           denom[i] = denom[i] * d;\n                denom[j] = denom[j] * (T{}\
    \ - d);\n            }\n        }\n        const auto inv = batch_inverse(denom);\n\
    \        for (std::size_t i = 0; i < n; ++i) weighted_[i] = weighted_[i] * inv[i];\n\
    \    }\n\n    T eval(T x) const {\n        const auto n = x_.size();\n       \
    \ std::vector<T> prefix(n, T{1});\n        for (std::size_t i = 1; i < n; ++i)\
    \ prefix[i] = prefix[i - 1] * (x - x_[i - 1]);\n        T y{}, suffix{1};\n  \
    \      for (std::size_t i = n; i > 0; --i) {\n            const auto j = i - 1;\n\
    \            y = y + weighted_[j] * prefix[j] * suffix;\n            suffix =\
    \ suffix * (x - x_[j]);\n        }\n        return y;\n    }\n};\n\n// Samples\
    \ at 0, 1, ..., n-1 in an exact field.\ntemplate<class Seq>\nauto lagrange_consecutive(const\
    \ Seq& y, typename Seq::value_type x) {\n    using T = typename Seq::value_type;\n\
    \    const std::size_t n = y.size();\n    if (!n) return T{};\n    std::vector<T>\
    \ prefix(n, T{1}), inv_fact(n, T{1});\n    T fact{1};\n    for (std::size_t i\
    \ = 1; i < n; ++i) {\n        fact = fact * static_cast<T>(i);\n        prefix[i]\
    \ = prefix[i - 1] * (x - static_cast<T>(i - 1));\n    }\n    if (fact == T{})\
    \ throw std::invalid_argument(\"consecutive interpolation nodes repeat\");\n \
    \   inv_fact.back() = batch_inverse_detail::inverse_of(fact);\n    for (std::size_t\
    \ i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * static_cast<T>(i);\n\
    \    T result{}, suffix{1};\n    for (std::size_t i = n; i > 0; --i) {\n     \
    \   const auto j = i - 1, k = n - i;\n        const T term = y[j] * prefix[j]\
    \ * suffix * inv_fact[j] * inv_fact[k];\n        result = k & 1 ? result - term\
    \ : result + term;\n        suffix = suffix * (x - static_cast<T>(j));\n    }\n\
    \    return result;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/math/SegmentedPrimeSieve.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#line 5 \"daily/math/SegmentedPrimeSieve.hpp\"\n#include <cstdint>\n#line 8\
    \ \"daily/math/SegmentedPrimeSieve.hpp\"\n\nnamespace eez::daily {\n\nclass SegmentedPrimeSieve\
    \ {\n    std::uint32_t limit_;\n    std::vector<std::uint32_t> primes_;\n\npublic:\n\
    \    explicit SegmentedPrimeSieve(std::uint32_t root_limit) : limit_(root_limit)\
    \ {\n        using U = std::uint64_t;\n        std::vector<bool> composite;\n\
    \        if (U(limit_) >= composite.max_size()) throw std::length_error(\"base\
    \ sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n#line 2 \"daily/dp/LinearRecurrence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/LinearRecurrence.hpp.html\n\
    \n#line 6 \"daily/dp/LinearRecurrence.hpp\"\n#include <functional>\n#line 9 \"\
    daily/dp/LinearRecurrence.hpp\"\n\nnamespace eez::daily {\n\n// c[j] multiplies\
    \ f(k - d + j), i.e. oldest first.\ntemplate<class T, class Add = std::plus<T>,\
    \ class Mul = std::multiplies<T>>\nT linear_recurrence_nth(const std::vector<T>&\
    \ initial, const std::vector<T>& c, std::uint64_t n,\n                       \
    \ T zero = T{}, T one = T{1}, Add add = {}, Mul mul = {}) {\n    const auto d\
    \ = c.size();\n    if (!d || initial.size() != d) throw std::invalid_argument(\"\
    linear recurrence size mismatch\");\n    if (n < d) return initial[static_cast<std::size_t>(n)];\n\
    \    auto product = [&](const std::vector<T>& a, const std::vector<T>& b) {\n\
    \        std::vector<T> p;\n        if (d > p.max_size() / 2 + p.max_size() %\
    \ 2) throw std::length_error(\"recurrence too large\");\n        p.assign(d +\
    \ (d - 1), zero);\n        for (std::size_t i = 0; i < d; ++i)\n            for\
    \ (std::size_t j = 0; j < d; ++j) p[i + j] = add(p[i + j], mul(a[i], b[j]));\n\
    \        for (std::size_t h = p.size(); h > d; --h) {\n            const auto\
    \ i = h - 1;\n            for (std::size_t j = 0; j < d; ++j) p[i - d + j] = add(p[i\
    \ - d + j], mul(p[i], c[j]));\n        }\n        p.resize(d, zero);\n       \
    \ return p;\n    };\n    std::vector<T> a(d, zero), r(d, zero);\n    r[0] = one;\n\
    \    if (d == 1) a[0] = c[0]; else a[1] = one;\n    for (; n; n >>= 1) {\n   \
    \     if (n & 1) r = product(r, a);\n        if (n > 1) a = product(a, a);\n \
    \   }\n    T answer = zero;\n    for (std::size_t i = 0; i < d; ++i) answer =\
    \ add(answer, mul(r[i], initial[i]));\n    return answer;\n}\n\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#include <bit>\n#line 8 \"daily/convolution/WalshHadamard.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Unnormalised transform (its square is N times the identity).\n\
    template<class T>\nvoid walsh_hadamard(std::vector<T>& a) {\n    const auto n\
    \ = a.size();\n    if (!n) return;\n    if (!std::has_single_bit(n)) throw std::invalid_argument(\"\
    WHT size must be a power of two\");\n    for (std::size_t k = 1; k < n; k <<=\
    \ 1) {\n        for (std::size_t i = 0; i < n; i += 2 * k) for (std::size_t j\
    \ = 0; j < k; ++j) {\n            const T x = a[i + j], y = a[i + k + j];\n  \
    \          a[i + j] = x + y;\n            a[i + k + j] = x - y;\n        }\n \
    \   }\n}\n\ntemplate<class T>\nvoid inverse_walsh_hadamard(std::vector<T>& a)\
    \ {\n    if (a.empty()) return;\n    walsh_hadamard(a);\n    const auto n = static_cast<T>(a.size());\n\
    \    if constexpr (requires { n.inv(); }) {\n        const auto scale = n.inv();\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] * scale;\n   \
    \ } else {\n        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] / n;\n\
    \    }\n}\n\ntemplate<class T>\nstd::vector<T> xor_convolution(std::vector<T>\
    \ a, std::vector<T> b) {\n    if (a.size() != b.size()) throw std::invalid_argument(\"\
    XOR convolution size mismatch\");\n    if (a.empty()) return a;\n    walsh_hadamard(a);\n\
    \    walsh_hadamard(b);\n    for (std::size_t i = 0; i < a.size(); ++i) a[i] =\
    \ a[i] * b[i];\n    inverse_walsh_hadamard(a);\n    return a;\n}\n\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/fps/fps998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/fps998.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n\
    #line 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 4 \"daily/fps/fps998.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\nusing ntt998::mint;\nusing ntt998::usize;\nusing ntt998::u64;\nusing poly\
    \ = std::vector<mint>;\ninline constexpr usize max_size = ntt998::max_size / 2;\n\
    \n// Return f^{-1} mod x^n. Coefficients beyond f.size() are zero.\ninline poly\
    \ inv(std::span<const mint> f, usize n) {\n    if (!n) return {};\n    if (n >\
    \ max_size) throw std::length_error(\"daily FPS inverse exceeds 2^22\");\n   \
    \ if (f.empty() || f[0] == mint{}) throw std::invalid_argument(\"nonzero constant\
    \ term required\");\n    poly g{f[0].inv()};\n    while (g.size() < n) {\n   \
    \     const auto next = std::min(n, g.size() * 2);\n        auto t = ntt998::convolution(f.first(std::min(next,\
    \ f.size())), g);\n        t.resize(next);\n        for (auto& x : t) x = -x;\n\
    \        t[0] += 2;\n        g = ntt998::convolution(g, t);\n        g.resize(next);\n\
    \    }\n    return g;\n}\ninline poly inv(std::span<const mint> f) { return inv(f,\
    \ f.size()); }\n\n// c[0] multiplies a[k-1], c[1] multiplies a[k-2], etc.\ninline\
    \ mint linear_recurrence(std::span<const mint> initial, std::span<const mint>\
    \ c, u64 k) {\n    const usize d = initial.size();\n    if (!d || c.size() !=\
    \ d) throw std::invalid_argument(\"initial and c must have the same positive length\"\
    );\n    if (k < d) return initial[static_cast<usize>(k)];\n    if (d >= max_size)\
    \ throw std::length_error(\"daily recurrence exceeds NTT limit\");\n    poly q(d+1);\n\
    \    q[0] = 1;\n    for (usize i = 0; i < d; ++i) q[i+1] = -c[i];\n    auto p\
    \ = ntt998::convolution(initial, q);\n    p.resize(d);\n    for (; k; k >>= 1)\
    \ {\n        auto neg = q;\n        for (usize i = 1; i < neg.size(); i += 2)\
    \ neg[i] = -neg[i];\n        auto a = ntt998::convolution(p, neg);\n        auto\
    \ b = ntt998::convolution(q, neg);\n        for (usize i = 0; i < d; ++i) p[i]\
    \ = a[2*i + (k & 1)];\n        for (usize i = 0; i <= d; ++i) q[i] = b[2*i];\n\
    \    }\n    return p[0]; // q[0] remains 1.\n}\n}\n#line 7 \"tests/daily_math_complements.cpp\"\
    \n\n#line 9 \"tests/daily_math_complements.cpp\"\n#include <array>\n#line 11 \"\
    tests/daily_math_complements.cpp\"\n#include <cassert>\n#line 13 \"tests/daily_math_complements.cpp\"\
    \n#include <limits>\n#include <numeric>\n#include <random>\n#line 17 \"tests/daily_math_complements.cpp\"\
    \n\nusing namespace eez::daily;\nusing U = std::uint64_t;\n\nstruct F {\n    static\
    \ constexpr int P = 101;\n    int v = 0;\n    F() = default;\n    F(long long\
    \ x) : v((x % P + P) % P) {}\n    friend bool operator==(F, F) = default;\n  \
    \  friend F operator+(F a, F b) { return a.v + b.v; }\n    friend F operator-(F\
    \ a, F b) { return a.v - b.v; }\n    friend F operator*(F a, F b) { return a.v\
    \ * b.v; }\n    friend F operator/(F a, F b) {\n        for(int c=0;c<P;++c) if\
    \ (F(c)*b==1) return a*F(c);\n        throw std::domain_error(\"inversion of zero\"\
    );\n    }\n};\n\nstatic bool trial(U a) {\n    if (a < 2) return false;\n    for\
    \ (U d = 2; d <= a / d; ++d) if (a % d == 0) return false;\n    return true;\n\
    }\n\nstatic void sieve() {\n    const SegmentedPrimeSieve p(100000);\n    assert(p.flags(1,0).empty());\n\
    \    assert((p.flags(0,2) == std::vector<bool>{false,false,true}));\n    assert((p.primes(0,7)\
    \ == std::vector<U>{2,3,5,7}));\n    assert(p.primes(11,11)==std::vector<U>{11});\n\
    \    assert(p.primes(121,121).empty());\n    assert(SegmentedPrimeSieve(1).primes(0,3)==(std::vector<U>{2,3}));\n\
    \    bool failed=false;\n    try { (void)SegmentedPrimeSieve(1).flags(4,4); }\
    \ catch(const std::out_of_range&) { failed=true; }\n    assert(failed);\n    std::mt19937_64\
    \ rng(1409);\n    for (int t=0;t<400;++t) {\n        const U a=rng()%(t%5==0 ?\
    \ 9999999800ULL : t%5==1 ? 100ULL : 9999900ULL);\n        const U m=rng()%90;\n\
    \        const auto f=p.flags(a,a+m);\n        assert(f.size()==m+1);\n      \
    \  for(U i=0;i<=m;++i) assert(f[i]==trial(a+i));\n    }\n    auto window=p.primes(9'999'999'800ULL,10'000'000'000ULL);\n\
    \    for(U i=9'999'999'800ULL;i<=10'000'000'000ULL;++i)\n        assert(std::binary_search(window.begin(),window.end(),i)==trial(i));\n\
    }\n\nstatic void interpolation() {\n    auto eval=[](const std::vector<F>& c,F\
    \ x) {\n        F ans;\n        for(auto i=c.size();i>0;--i) ans=ans*x+c[i-1];\n\
    \        return ans;\n    };\n    std::mt19937 rng(234);\n    for(int z=0;z<300;++z)\
    \ {\n        const int n=z%101;\n        std::vector<F> c(n),x,y,s(n);\n     \
    \   std::array<int,101> order;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),rng);\n        for(auto& a:c)\
    \ a=int(rng()%101);\n        for(int i=0;i<n;++i) {\n            x.emplace_back(order[i]);\n\
    \            y.push_back(eval(c,x.back()));\n            s[i]=eval(c,i);\n   \
    \     }\n        const auto inv=batch_inverse(s);\n        for(int i=0;i<n;++i)\
    \ assert(inv[i] == (s[i]==0 ? F{} : F(1)/s[i]));\n        const LagrangeInterpolation\
    \ a(x,y);\n        for(int i=-20;i<110;++i) if (z%4==0 || i%5==0) {\n        \
    \    F want = eval(c,i);\n            assert(a.eval(i)==want && lagrange_consecutive(s,i)==want);\n\
    \        }\n    }\n    std::vector<F> across_characteristic(101, F(7));\n    assert(lagrange_consecutive(across_characteristic,102)==7);\n\
    \    bool failed=false;\n    across_characteristic.push_back(1);\n    try { (void)lagrange_consecutive(across_characteristic,102);\
    \ } catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    \    failed=false;\n    try { (void)LagrangeInterpolation(std::vector<F>{1,102},std::vector<F>{2,3});\
    \ }\n    catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nstatic void recurrence() {\n    std::mt19937 rng(1337);\n    using M=fps998::mint;\n\
    \    for (int t=0;t<250;++t) {\n        const auto d=1+rng()%21;\n        const\
    \ auto n=rng()%400;\n        std::vector<M> a(d),c(d);\n        for(auto& x:a)\
    \ x=rng();\n        for(auto& x:c) x=rng();\n        auto ref=a;\n        while(ref.size()<=n)\
    \ {\n            M sum;\n            for(std::size_t j=0;j<d;++j) sum+=ref[ref.size()-d+j]*c[j];\n\
    \            ref.push_back(sum);\n        }\n        assert(linear_recurrence_nth(a,c,n)==ref[n]);\n\
    \        if(t<30) {\n            auto rev=c;\n            std::reverse(rev.begin(),rev.end());\n\
    \            const U k=(U(rng())<<32)|rng();\n            assert(linear_recurrence_nth(a,c,k)==fps998::linear_recurrence(a,rev,k));\n\
    \        }\n    }\n    constexpr int inf=1'000'000;\n    auto add=[](int a,int\
    \ b){ return std::min(a,b); };\n    auto mul=[=](int a,int b){ return std::min(inf,a+b);\
    \ };\n    assert(linear_recurrence_nth(std::vector{0,10},std::vector{1,5},10,inf,0,add,mul)==5);\n\
    \    assert(linear_recurrence_nth(std::vector<U>{7},std::vector<U>{1},std::numeric_limits<U>::max())==7);\n\
    \    struct Opaque {\n        unsigned v;\n        explicit Opaque(unsigned value)\
    \ : v(value) {}\n    };\n    const auto plus = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v + b.v); };\n    const auto times = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v * b.v); };\n    assert(linear_recurrence_nth(std::vector{Opaque(0),Opaque(1)},\n\
    \        std::vector{Opaque(1),Opaque(1)},10,Opaque(0),Opaque(1),plus,times).v==55);\n\
    \n}\n\nstatic void transforms() {\n    std::mt19937 rng(217);\n    for(int t=0;t<60;++t)\
    \ {\n        const std::size_t n=std::size_t{1}<<(rng()%8);\n        std::vector<long\
    \ long> a(n),b(n),want(n);\n        for(auto& x:a) x=int(rng()%100)-50;\n    \
    \    for(auto& x:b) x=int(rng()%100)-50;\n        for(std::size_t i=0;i<n;++i)\
    \ for(std::size_t j=0;j<n;++j) want[i^j]+=a[i]*b[j];\n        assert(xor_convolution(a,b)==want);\n\
    \        auto f=a;\n        walsh_hadamard(f);\n        for(std::size_t s=0;s<n;++s)\
    \ {\n            long long k=0;\n            for(std::size_t i=0;i<n;++i) k+=std::popcount(i&s)%2\
    \ ? -a[i] : a[i];\n            assert(f[s]==k);\n        }\n        inverse_walsh_hadamard(f);\n\
    \        assert(f==a);\n    }\n    assert(xor_convolution(std::vector<int>{},std::vector<int>{}).empty());\n\
    \    bool failed=false;\n    try { std::vector<int> a(3); walsh_hadamard(a); }\
    \ catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nint main() {\n    sieve();\n    interpolation();\n    recurrence();\n   \
    \ transforms();\n}\n"
  code: "#include \"../daily/math/BatchInverse.hpp\"\n#include \"../daily/math/LagrangeInterpolation.hpp\"\
    \n#include \"../daily/math/SegmentedPrimeSieve.hpp\"\n#include \"../daily/dp/LinearRecurrence.hpp\"\
    \n#include \"../daily/convolution/WalshHadamard.hpp\"\n#include \"../daily/fps/fps998.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U = std::uint64_t;\n\n\
    struct F {\n    static constexpr int P = 101;\n    int v = 0;\n    F() = default;\n\
    \    F(long long x) : v((x % P + P) % P) {}\n    friend bool operator==(F, F)\
    \ = default;\n    friend F operator+(F a, F b) { return a.v + b.v; }\n    friend\
    \ F operator-(F a, F b) { return a.v - b.v; }\n    friend F operator*(F a, F b)\
    \ { return a.v * b.v; }\n    friend F operator/(F a, F b) {\n        for(int c=0;c<P;++c)\
    \ if (F(c)*b==1) return a*F(c);\n        throw std::domain_error(\"inversion of\
    \ zero\");\n    }\n};\n\nstatic bool trial(U a) {\n    if (a < 2) return false;\n\
    \    for (U d = 2; d <= a / d; ++d) if (a % d == 0) return false;\n    return\
    \ true;\n}\n\nstatic void sieve() {\n    const SegmentedPrimeSieve p(100000);\n\
    \    assert(p.flags(1,0).empty());\n    assert((p.flags(0,2) == std::vector<bool>{false,false,true}));\n\
    \    assert((p.primes(0,7) == std::vector<U>{2,3,5,7}));\n    assert(p.primes(11,11)==std::vector<U>{11});\n\
    \    assert(p.primes(121,121).empty());\n    assert(SegmentedPrimeSieve(1).primes(0,3)==(std::vector<U>{2,3}));\n\
    \    bool failed=false;\n    try { (void)SegmentedPrimeSieve(1).flags(4,4); }\
    \ catch(const std::out_of_range&) { failed=true; }\n    assert(failed);\n    std::mt19937_64\
    \ rng(1409);\n    for (int t=0;t<400;++t) {\n        const U a=rng()%(t%5==0 ?\
    \ 9999999800ULL : t%5==1 ? 100ULL : 9999900ULL);\n        const U m=rng()%90;\n\
    \        const auto f=p.flags(a,a+m);\n        assert(f.size()==m+1);\n      \
    \  for(U i=0;i<=m;++i) assert(f[i]==trial(a+i));\n    }\n    auto window=p.primes(9'999'999'800ULL,10'000'000'000ULL);\n\
    \    for(U i=9'999'999'800ULL;i<=10'000'000'000ULL;++i)\n        assert(std::binary_search(window.begin(),window.end(),i)==trial(i));\n\
    }\n\nstatic void interpolation() {\n    auto eval=[](const std::vector<F>& c,F\
    \ x) {\n        F ans;\n        for(auto i=c.size();i>0;--i) ans=ans*x+c[i-1];\n\
    \        return ans;\n    };\n    std::mt19937 rng(234);\n    for(int z=0;z<300;++z)\
    \ {\n        const int n=z%101;\n        std::vector<F> c(n),x,y,s(n);\n     \
    \   std::array<int,101> order;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),rng);\n        for(auto& a:c)\
    \ a=int(rng()%101);\n        for(int i=0;i<n;++i) {\n            x.emplace_back(order[i]);\n\
    \            y.push_back(eval(c,x.back()));\n            s[i]=eval(c,i);\n   \
    \     }\n        const auto inv=batch_inverse(s);\n        for(int i=0;i<n;++i)\
    \ assert(inv[i] == (s[i]==0 ? F{} : F(1)/s[i]));\n        const LagrangeInterpolation\
    \ a(x,y);\n        for(int i=-20;i<110;++i) if (z%4==0 || i%5==0) {\n        \
    \    F want = eval(c,i);\n            assert(a.eval(i)==want && lagrange_consecutive(s,i)==want);\n\
    \        }\n    }\n    std::vector<F> across_characteristic(101, F(7));\n    assert(lagrange_consecutive(across_characteristic,102)==7);\n\
    \    bool failed=false;\n    across_characteristic.push_back(1);\n    try { (void)lagrange_consecutive(across_characteristic,102);\
    \ } catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    \    failed=false;\n    try { (void)LagrangeInterpolation(std::vector<F>{1,102},std::vector<F>{2,3});\
    \ }\n    catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nstatic void recurrence() {\n    std::mt19937 rng(1337);\n    using M=fps998::mint;\n\
    \    for (int t=0;t<250;++t) {\n        const auto d=1+rng()%21;\n        const\
    \ auto n=rng()%400;\n        std::vector<M> a(d),c(d);\n        for(auto& x:a)\
    \ x=rng();\n        for(auto& x:c) x=rng();\n        auto ref=a;\n        while(ref.size()<=n)\
    \ {\n            M sum;\n            for(std::size_t j=0;j<d;++j) sum+=ref[ref.size()-d+j]*c[j];\n\
    \            ref.push_back(sum);\n        }\n        assert(linear_recurrence_nth(a,c,n)==ref[n]);\n\
    \        if(t<30) {\n            auto rev=c;\n            std::reverse(rev.begin(),rev.end());\n\
    \            const U k=(U(rng())<<32)|rng();\n            assert(linear_recurrence_nth(a,c,k)==fps998::linear_recurrence(a,rev,k));\n\
    \        }\n    }\n    constexpr int inf=1'000'000;\n    auto add=[](int a,int\
    \ b){ return std::min(a,b); };\n    auto mul=[=](int a,int b){ return std::min(inf,a+b);\
    \ };\n    assert(linear_recurrence_nth(std::vector{0,10},std::vector{1,5},10,inf,0,add,mul)==5);\n\
    \    assert(linear_recurrence_nth(std::vector<U>{7},std::vector<U>{1},std::numeric_limits<U>::max())==7);\n\
    \    struct Opaque {\n        unsigned v;\n        explicit Opaque(unsigned value)\
    \ : v(value) {}\n    };\n    const auto plus = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v + b.v); };\n    const auto times = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v * b.v); };\n    assert(linear_recurrence_nth(std::vector{Opaque(0),Opaque(1)},\n\
    \        std::vector{Opaque(1),Opaque(1)},10,Opaque(0),Opaque(1),plus,times).v==55);\n\
    \n}\n\nstatic void transforms() {\n    std::mt19937 rng(217);\n    for(int t=0;t<60;++t)\
    \ {\n        const std::size_t n=std::size_t{1}<<(rng()%8);\n        std::vector<long\
    \ long> a(n),b(n),want(n);\n        for(auto& x:a) x=int(rng()%100)-50;\n    \
    \    for(auto& x:b) x=int(rng()%100)-50;\n        for(std::size_t i=0;i<n;++i)\
    \ for(std::size_t j=0;j<n;++j) want[i^j]+=a[i]*b[j];\n        assert(xor_convolution(a,b)==want);\n\
    \        auto f=a;\n        walsh_hadamard(f);\n        for(std::size_t s=0;s<n;++s)\
    \ {\n            long long k=0;\n            for(std::size_t i=0;i<n;++i) k+=std::popcount(i&s)%2\
    \ ? -a[i] : a[i];\n            assert(f[s]==k);\n        }\n        inverse_walsh_hadamard(f);\n\
    \        assert(f==a);\n    }\n    assert(xor_convolution(std::vector<int>{},std::vector<int>{}).empty());\n\
    \    bool failed=false;\n    try { std::vector<int> a(3); walsh_hadamard(a); }\
    \ catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nint main() {\n    sieve();\n    interpolation();\n    recurrence();\n   \
    \ transforms();\n}\n"
  dependsOn:
  - daily/math/BatchInverse.hpp
  - daily/math/LagrangeInterpolation.hpp
  - daily/math/SegmentedPrimeSieve.hpp
  - daily/dp/LinearRecurrence.hpp
  - daily/convolution/WalshHadamard.hpp
  - daily/fps/fps998.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/daily_math_complements.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_math_complements.cpp
layout: document
redirect_from:
- /library/tests/daily_math_complements.cpp
- /library/tests/daily_math_complements.cpp.html
title: tests/daily_math_complements.cpp
---
