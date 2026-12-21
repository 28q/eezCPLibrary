---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/linear-algebra/RectangularPermanent.hpp
    title: "\u9577\u65B9\u5F62\u884C\u5217\u306E\u30D1\u30FC\u30DE\u30CD\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"verify/custom/rectangular_permanent.cpp\"\n#include <iostream>\n\
    #include <limits>\n#include <vector>\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#line 11 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 2 \"daily/linear-algebra/RectangularPermanent.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html\n\
    // Rectangular permanent and optionally every formal entry derivative, division-free.\n\
    \n#line 12 \"daily/linear-algebra/RectangularPermanent.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct RectangularPermanent {\n    T value;\n    std::vector<T>\
    \ gradient; // row-major, empty if not requested\n};\n\ntemplate<class T>\n[[nodiscard]]\
    \ RectangularPermanent<T> rectangular_permanent(\n        std::size_t rows,std::size_t\
    \ cols,std::span<const T> matrix,T zero,T one,\n        bool with_gradient=false,std::uint64_t\
    \ work_budget=std::uint64_t(1)<<26) {\n    using U=std::uint64_t;\n    using Size=std::size_t;\n\
    \    if (cols && rows>std::numeric_limits<Size>::max()/cols)\n        throw std::length_error(\"\
    rectangular permanent shape overflow\");\n    const Size entries=rows*cols;\n\
    \    if (matrix.size()!=entries) throw std::invalid_argument(\"wrong rectangular\
    \ matrix size\");\n    if (rows==0) return {one,{}};\n    if (rows>cols) return\
    \ {zero,std::vector<T>(with_gradient?entries:0,zero)};\n    if (cols>=std::numeric_limits<U>::digits)\n\
    \        throw std::length_error(\"too many columns for rectangular permanent\"\
    );\n    const U masks=U(1)<<cols;\n    if (rows>work_budget/masks)\n        throw\
    \ std::length_error(\"rectangular permanent work budget exceeded\");\n\n    //\
    \ For |S|=j, use (-1)^(m-j) binom(n-j,m-j).\n    std::vector<T> weights(rows+1,zero),\
    \ pascal(cols+1,zero);\n    pascal[0]=one;\n    const Size omitted=cols-rows;\n\
    \    for (Size t=0;t<=cols;++t) {\n        if (t) for (Size k=t;k>0;--k) pascal[k]=pascal[k]+pascal[k-1];\n\
    \        if (t>=omitted) {\n            const Size j=cols-t;\n            weights[j]=(rows-j)%2\
    \ ? zero-pascal[omitted] : pascal[omitted];\n        }\n    }\n\n    RectangularPermanent<T>\
    \ answer{zero,std::vector<T>(with_gradient?entries:0,zero)};\n    std::vector<T>\
    \ totals(rows,zero), prefix(with_gradient?rows:0,zero),\n                   current(with_gradient?rows:0,zero),\
    \ pending(with_gradient?entries:0,zero);\n    for (U s=0;s<masks;++s) {\n    \
    \    if (s) {\n            for (U change=s^(s-1);change;change&=change-1) {\n\
    \                const Size j=std::countr_zero(change);\n                const\
    \ bool inserted=((s>>j)&1)!=0;\n                for (Size i=0;i<rows;++i) {\n\
    \                    const T& x=matrix[i*cols+j];\n                    totals[i]=inserted\
    \ ? totals[i]+x : totals[i]-x;\n                }\n            }\n        }\n\
    \        const Size used=std::popcount(s);\n        if (used<=rows) {\n      \
    \      T all=weights[used];\n            for (Size i=0;i<rows;++i) {\n       \
    \         if (with_gradient) prefix[i]=all;\n                all=all*totals[i];\n\
    \            }\n            answer.value=answer.value+all;\n            if (with_gradient)\
    \ {\n                T suffix=one;\n                for (Size i=rows;i--;) {\n\
    \                    current[i]=prefix[i]*suffix;\n                    suffix=totals[i]*suffix;\n\
    \                }\n            }\n        } else if (with_gradient) {\n     \
    \       for (auto& x:current) x=zero;\n        }\n\n        if (with_gradient)\
    \ {\n            // Each carry merges two adjacent groups of 2^j masks. The right\n\
    \            // group alone has bit j set, before merging the saved left group.\n\
    \            const Size carry=std::countr_one(s);\n            for (Size j=0;j<carry;++j)\n\
    \                for (Size i=0;i<rows;++i) {\n                    const Size k=i*cols+j;\n\
    \                    answer.gradient[k]=answer.gradient[k]+current[i];\n     \
    \               current[i]=pending[j*rows+i]+current[i];\n                }\n\
    \            if (carry<cols)\n                for (Size i=0;i<rows;++i) pending[carry*rows+i]=current[i];\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 6\
    \ \"verify/custom/rectangular_permanent.cpp\"\n\nint main() {\n    using eez::daily::ntt998::mint;\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ m,n;\n    int with_gradient;\n    while (std::cin>>m>>n>>with_gradient) {\n\
    \        if (n && m>std::numeric_limits<std::size_t>::max()/n) return 1;\n   \
    \     std::vector<mint> a(m*n);\n        for (auto& x:a) { long long v; if (!(std::cin>>v))\
    \ return 1; x=v; }\n        const auto p=eez::daily::rectangular_permanent<mint>(m,n,a,0,1,with_gradient!=0);\n\
    \        std::cout<<p.value.val();\n        for (const auto x:p.gradient) std::cout<<'\
    \ '<<x.val();\n        std::cout<<'\\n';\n    }\n}\n"
  code: "#include <iostream>\n#include <limits>\n#include <vector>\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include \"../../daily/linear-algebra/RectangularPermanent.hpp\"\n\nint main()\
    \ {\n    using eez::daily::ntt998::mint;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t m,n;\n    int with_gradient;\n  \
    \  while (std::cin>>m>>n>>with_gradient) {\n        if (n && m>std::numeric_limits<std::size_t>::max()/n)\
    \ return 1;\n        std::vector<mint> a(m*n);\n        for (auto& x:a) { long\
    \ long v; if (!(std::cin>>v)) return 1; x=v; }\n        const auto p=eez::daily::rectangular_permanent<mint>(m,n,a,0,1,with_gradient!=0);\n\
    \        std::cout<<p.value.val();\n        for (const auto x:p.gradient) std::cout<<'\
    \ '<<x.val();\n        std::cout<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/linear-algebra/RectangularPermanent.hpp
  isVerificationFile: false
  path: verify/custom/rectangular_permanent.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/rectangular_permanent.cpp
layout: document
redirect_from:
- /library/verify/custom/rectangular_permanent.cpp
- /library/verify/custom/rectangular_permanent.cpp.html
title: verify/custom/rectangular_permanent.cpp
---
