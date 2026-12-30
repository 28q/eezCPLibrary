---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/BlackBoxDeterminant.hpp
    title: "\u884C\u5217\u30D9\u30AF\u30C8\u30EB\u7A4D\u306B\u3088\u308B\u30D6\u30E9\
      \u30C3\u30AF\u30DC\u30C3\u30AF\u30B9\u884C\u5217\u5F0F\uFF08\u691C\u8A3C\u4ED8\
      \u304D\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sparse_matrix_det
    links:
    - https://judge.yosupo.jp/problem/sparse_matrix_det
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sparse_matrix_det\"\n#line\
    \ 2 \"fast/linear-algebra/BlackBoxDeterminant.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::black_box {\n//\
    \ The random stream only affects whether a certificate is found.\n// apply must\
    \ be one fixed linear map over the exact field F.\nenum class Status { invertible,\
    \ singular, unknown };\ntemplate<class F> struct Certificate {\n    int n;\n \
    \   Status status;\n    F determinant;\n    std::vector<F> kernel, diagonal, row,\
    \ column, relation;\n};\n\nnamespace detail {\ntemplate<class F> using Vec = std::vector<F>;\n\
    template<class F, class Apply>\nVec<F> product(Apply& apply, const Vec<F>& x)\
    \ {\n    Vec<F> y = apply(x);\n    if (y.size() != x.size()) throw std::invalid_argument(\"\
    matrix-vector dimension\");\n    return y;\n}\ntemplate<class F>\nvoid scale(Vec<F>&\
    \ x, const Vec<F>& d) {\n    for (std::size_t i = 0; i < x.size(); ++i) x[i] =\
    \ x[i] * d[i];\n}\ntemplate<class F>\nbool zero(const Vec<F>& x) {\n    return\
    \ std::all_of(x.begin(), x.end(), [](const F& a) { return a == F(0); });\n}\n\n\
    // Berlekamp--Massey. Keep the order separately: trailing zero\n// feedback coefficients\
    \ are meaningful for an initial transient.\ntemplate<class F>\nVec<F> minimal(const\
    \ Vec<F>& s) {\n    Vec<F> c{F(1)}, backup{F(1)};\n    F prev(1);\n    int len\
    \ = 0, shift = 1;\n    for (int r = 0; r < int(s.size()); ++r) {\n        F delta\
    \ = s[r];\n        for (int j = 1; j <= len; ++j) delta = delta + c[j] * s[r-j];\n\
    \        if (delta == F(0)) { ++shift; continue; }\n        const F coeff = delta\
    \ * prev.inv();\n        const bool grow = 2 * len <= r;\n        Vec<F> old;\n\
    \        if (grow) old = c;\n        if (c.size() < backup.size() + shift)\n \
    \           c.resize(backup.size() + shift, F(0));\n        for (int j = 0; j\
    \ < int(backup.size()); ++j)\n            c[j+shift] = c[j+shift] - coeff * backup[j];\n\
    \        if (grow) {\n            len = r + 1 - len;\n            backup = std::move(old);\n\
    \            prev = delta;\n            shift = 1;\n        } else ++shift;\n\
    \    }\n    c.resize(len + 1, F(0));\n    std::reverse(c.begin(), c.end());\n\
    \    return c;\n}\ntemplate<class F, class Apply>\nVec<F> polynomial(const Certificate<F>&\
    \ c, Apply& apply) {\n    Vec<F> s(2*c.n, F(0)), x = c.column;\n    for (int k\
    \ = 0; k < 2*c.n; ++k) {\n        F t(0);\n        for (int i = 0; i < c.n; ++i)\
    \ t = t + c.row[i] * x[i];\n        s[k] = t;\n        if (k + 1 != 2*c.n) {\n\
    \            scale(x, c.diagonal);\n            x = product(apply, x);\n     \
    \   }\n    }\n    return minimal(s);\n}\ntemplate<class F>\nF det(const Certificate<F>&\
    \ c) {\n    F d(1);\n    for (const F& a : c.diagonal) d = d * a;\n    if (c.n\
    \ % 2) d = F(0) - d;\n    return c.relation[0] * d.inv();\n}\n// D * ((p(x) -\
    \ p(0))/x)(A D) * rhs, p monic of positive degree.\ntemplate<class F, class Apply>\n\
    Vec<F> quotient(const Certificate<F>& c, Apply& apply, const Vec<F>& rhs) {\n\
    \    Vec<F> x = rhs;\n    for (int j = int(c.relation.size())-2; j >= 1; --j)\
    \ {\n        scale(x, c.diagonal);\n        x = product(apply, x);\n        for\
    \ (int i = 0; i < c.n; ++i) x[i] = x[i] + c.relation[j] * rhs[i];\n    }\n   \
    \ scale(x, c.diagonal);\n    return x;\n}\ntemplate<class F>\nbool shape(const\
    \ Certificate<F>& c) {\n    const auto n = std::size_t(c.n);\n    return c.status\
    \ == Status::invertible && c.kernel.empty() &&\n           c.diagonal.size() ==\
    \ n && c.row.size() == n && c.column.size() == n &&\n           c.relation.size()\
    \ == n+1 && c.relation.back() == F(1) &&\n           !(c.relation.front() == F(0))\
    \ &&\n           std::none_of(c.diagonal.begin(), c.diagonal.end(),\n        \
    \                [](const F& a) { return a == F(0); });\n}\n} // namespace detail\n\
    \ntemplate<class F, class Apply, class Draw>\nCertificate<F> analyze(int n, Apply\
    \ apply, Draw draw, int trials = 3) {\n    if (n < 0 || trials < 0) throw std::invalid_argument(\"\
    negative size or trials\");\n    if (n > INT_MAX/4) throw std::length_error(\"\
    matrix dimension\");\n    if (!n) return {0, Status::invertible, F(1), {}, {},\
    \ {}, {}, {F(1)}};\n    for (int round = 0; round < trials; ++round) {\n     \
    \   Certificate<F> c{n, Status::unknown, F(0), {}, {}, {}, {}, {}};\n        for\
    \ (auto* w : {&c.diagonal, &c.row, &c.column}) {\n            w->reserve(n);\n\
    \            for (int i = 0; i < n; ++i) w->push_back(draw());\n        }\n  \
    \      for (F& a : c.diagonal) if (a == F(0)) a = F(1);\n        c.relation =\
    \ detail::polynomial(c, apply);\n        if (c.relation.front() == F(0)) {\n \
    \           auto z = detail::quotient(c, apply, c.column);\n            if (!detail::zero(z)\
    \ && detail::zero(detail::product(apply, z)))\n                return {n, Status::singular,\
    \ F(0), std::move(z), {}, {}, {}, {}};\n        } else if (int(c.relation.size())\
    \ == n+1) {\n            c.determinant = detail::det(c);\n            c.status\
    \ = Status::invertible;\n            return c;\n        }\n    }\n    return {n,\
    \ Status::unknown, F(0), {}, {}, {}, {}, {}};\n}\n\ntemplate<class F, class Apply>\n\
    bool verify(const Certificate<F>& c, Apply apply) {\n    if (c.n < 0 || c.n >\
    \ INT_MAX/4) return false;\n    if (c.status == Status::singular)\n        return\
    \ c.determinant == F(0) && c.kernel.size() == std::size_t(c.n) &&\n          \
    \     c.diagonal.empty() && c.row.empty() && c.column.empty() && c.relation.empty()\
    \ &&\n               !detail::zero(c.kernel) && detail::zero(detail::product(apply,\
    \ c.kernel));\n    return detail::shape(c) && detail::det(c) == c.determinant\
    \ &&\n           detail::polynomial(c, apply) == c.relation;\n}\n\n// Use a verified\
    \ invertible certificate for the same operator.\n// Re-evaluate only the residual,\
    \ not the full scalar recurrence.\ntemplate<class F, class Apply>\nstd::vector<F>\
    \ solve(const Certificate<F>& c, Apply apply, const std::vector<F>& rhs) {\n \
    \   if (c.n < 0 || c.n > INT_MAX/4 || rhs.size() != std::size_t(c.n))\n      \
    \  throw std::invalid_argument(\"right-hand side dimension\");\n    if (!detail::shape(c)\
    \ || !(detail::det(c) == c.determinant))\n        throw std::logic_error(\"invertible\
    \ certificate required\");\n    if (!c.n) return {};\n    auto x = detail::quotient(c,\
    \ apply, rhs);\n    const F a = F(0) - c.relation.front().inv();\n    for (auto&\
    \ t : x) t = t * a;\n    if (!(detail::product(apply, x) == rhs)) throw std::logic_error(\"\
    nonzero residual\");\n    return x;\n}\n} // namespace eez::fast::black_box\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include <span>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp\"\
    \n#include <iostream>\n#include <random>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;using F=eez::daily::ntt998::mint;namespace\
    \ bb=eez::fast::black_box;\n struct E{int i,j;F a;};std::vector<E> e(m);for(auto&\
    \ [i,j,c]:e){int k;std::cin>>i>>j>>k;c=k;}\n auto apply=[&](const std::vector<F>&\
    \ v){std::vector<F> r(n);for(auto [i,j,c]:e)r[i]+=c*v[j];return r;};\n std::mt19937\
    \ rng(816372);auto draw=[&]{return F(rng()%998244353);};\n auto c=bb::analyze<F>(n,apply,draw,8);\n\
    \ if(c.status==bb::Status::unknown){std::cerr<<\"no certificate\\n\";return 2;}\n\
    \ std::cout<<c.determinant.val()<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sparse_matrix_det\"\n#include\
    \ \"../../fast/linear-algebra/BlackBoxDeterminant.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\n#include <random>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;using F=eez::daily::ntt998::mint;namespace\
    \ bb=eez::fast::black_box;\n struct E{int i,j;F a;};std::vector<E> e(m);for(auto&\
    \ [i,j,c]:e){int k;std::cin>>i>>j>>k;c=k;}\n auto apply=[&](const std::vector<F>&\
    \ v){std::vector<F> r(n);for(auto [i,j,c]:e)r[i]+=c*v[j];return r;};\n std::mt19937\
    \ rng(816372);auto draw=[&]{return F(rng()%998244353);};\n auto c=bb::analyze<F>(n,apply,draw,8);\n\
    \ if(c.status==bb::Status::unknown){std::cerr<<\"no certificate\\n\";return 2;}\n\
    \ std::cout<<c.determinant.val()<<'\\n';\n}\n"
  dependsOn:
  - fast/linear-algebra/BlackBoxDeterminant.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp.html
title: verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
---
