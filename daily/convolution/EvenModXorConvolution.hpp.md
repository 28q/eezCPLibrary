---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dyadic_field_and_cover.cpp
    title: tests/daily_dyadic_field_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/EvenModXorConvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/EvenModXorConvolution.hpp
  bundledCode: "#line 2 \"daily/convolution/EvenModXorConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/EvenModXorConvolution.hpp.html\n\
    #line 2 \"daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unnormalised transform (its square is N times the\
    \ identity).\ntemplate<class T>\nvoid walsh_hadamard(std::vector<T>& a) {\n  \
    \  const auto n = a.size();\n    if (!n) return;\n    if (!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"WHT size must be a power of two\");\n    for (std::size_t\
    \ k = 1; k < n; k <<= 1) {\n        for (std::size_t i = 0; i < n; i += 2 * k)\
    \ for (std::size_t j = 0; j < k; ++j) {\n            const T x = a[i + j], y =\
    \ a[i + k + j];\n            a[i + j] = x + y;\n            a[i + k + j] = x -\
    \ y;\n        }\n    }\n}\n\ntemplate<class T>\nvoid inverse_walsh_hadamard(std::vector<T>&\
    \ a) {\n    if (a.empty()) return;\n    walsh_hadamard(a);\n    const auto n =\
    \ static_cast<T>(a.size());\n    if constexpr (requires { n.inv(); }) {\n    \
    \    const auto scale = n.inv();\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) a[i] = a[i] * scale;\n    } else {\n        for (std::size_t i = 0; i <\
    \ a.size(); ++i) a[i] = a[i] / n;\n    }\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ xor_convolution(std::vector<T> a, std::vector<T> b) {\n    if (a.size() != b.size())\
    \ throw std::invalid_argument(\"XOR convolution size mismatch\");\n    if (a.empty())\
    \ return a;\n    walsh_hadamard(a);\n    walsh_hadamard(b);\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) a[i] = a[i] * b[i];\n    inverse_walsh_hadamard(a);\n\
    \    return a;\n}\n\n}  // namespace eez::daily\n#line 4 \"daily/convolution/EvenModXorConvolution.hpp\"\
    \n\n#line 6 \"daily/convolution/EvenModXorConvolution.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#line 11 \"daily/convolution/EvenModXorConvolution.hpp\"\
    \n\nnamespace eez::daily {\nnamespace even_xor_detail {\n// The low 128 bits suffice\
    \ for the transform, including its exact final division.\nstruct Wide {\n    using\
    \ U=std::uint64_t;\n    U lo=0,hi=0;\n    friend Wide operator+(Wide a,Wide b)\
    \ {\n        const auto lo=a.lo+b.lo;\n        return {lo,a.hi+b.hi+(lo<a.lo)};\n\
    \    }\n    friend Wide operator-(Wide a,Wide b) {\n        return {a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo)};\n\
    \    }\n    friend Wide operator*(Wide a,Wide b) {\n        constexpr auto mask=U{0xffffffff};\n\
    \        const auto ll=(a.lo&mask)*(b.lo&mask);\n        const auto lh=(a.lo&mask)*(b.lo>>32);\n\
    \        const auto hl=(a.lo>>32)*(b.lo&mask);\n        const auto mid=(ll>>32)+(lh&mask)+(hl&mask);\n\
    \        const auto carry=(a.lo>>32)*(b.lo>>32)+(lh>>32)+(hl>>32)+(mid>>32);\n\
    \        return {a.lo*b.lo,carry+a.lo*b.hi+a.hi*b.lo};\n    }\n};\n}  // namespace\
    \ even_xor_detail\n\n// XOR convolution modulo 2^bits for bits in [0,64]. bits=64\
    \ gives unsigned wrap.\ninline std::vector<std::uint64_t> xor_convolution_power_of_two(\n\
    \    std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,unsigned\
    \ bits=64) {\n    using U=std::uint64_t;\n    using W=even_xor_detail::Wide;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(bits>64\
    \ || a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))\n \
    \       throw std::invalid_argument(\"invalid dyadic XOR convolution dimensions\"\
    );\n    std::vector<U> out(a.size());\n    if(a.empty() || bits==0) return out;\n\
    \    const auto shift=std::countr_zero(a.size());\n    const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;\n\
    \    if(!shift) { out[0]=(a[0]*b[0])&mask; return out; }\n    if(bits+shift<=64)\
    \ {\n        std::vector<U> x(a.begin(),a.end()), y(b.begin(),b.end());\n    \
    \    walsh_hadamard(x);\n        walsh_hadamard(y);\n        for(std::size_t i=0;i<x.size();++i)\
    \ x[i]*=y[i];\n        walsh_hadamard(x);\n        for(std::size_t i=0;i<x.size();++i)\
    \ out[i]=(x[i]>>shift)&mask;\n        return out;\n    }\n    std::vector<W> x(a.size()),y(b.size());\n\
    \    for(std::size_t i=0;i<a.size();++i) { x[i].lo=a[i]&mask; y[i].lo=b[i]&mask;\
    \ }\n    walsh_hadamard(x);\n    walsh_hadamard(y);\n    for(std::size_t i=0;i<x.size();++i)\
    \ x[i]=x[i]*y[i];\n    walsh_hadamard(x);\n    for(std::size_t i=0;i<x.size();++i)\n\
    \        out[i]=((x[i].lo>>shift)|(x[i].hi<<(64-shift)))&mask;\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/EvenModXorConvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/EvenModXorConvolution.hpp.html\n\
    #include \"WalshHadamard.hpp\"\n\n#include <bit>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace even_xor_detail {\n// The low 128 bits suffice for the\
    \ transform, including its exact final division.\nstruct Wide {\n    using U=std::uint64_t;\n\
    \    U lo=0,hi=0;\n    friend Wide operator+(Wide a,Wide b) {\n        const auto\
    \ lo=a.lo+b.lo;\n        return {lo,a.hi+b.hi+(lo<a.lo)};\n    }\n    friend Wide\
    \ operator-(Wide a,Wide b) {\n        return {a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo)};\n\
    \    }\n    friend Wide operator*(Wide a,Wide b) {\n        constexpr auto mask=U{0xffffffff};\n\
    \        const auto ll=(a.lo&mask)*(b.lo&mask);\n        const auto lh=(a.lo&mask)*(b.lo>>32);\n\
    \        const auto hl=(a.lo>>32)*(b.lo&mask);\n        const auto mid=(ll>>32)+(lh&mask)+(hl&mask);\n\
    \        const auto carry=(a.lo>>32)*(b.lo>>32)+(lh>>32)+(hl>>32)+(mid>>32);\n\
    \        return {a.lo*b.lo,carry+a.lo*b.hi+a.hi*b.lo};\n    }\n};\n}  // namespace\
    \ even_xor_detail\n\n// XOR convolution modulo 2^bits for bits in [0,64]. bits=64\
    \ gives unsigned wrap.\ninline std::vector<std::uint64_t> xor_convolution_power_of_two(\n\
    \    std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,unsigned\
    \ bits=64) {\n    using U=std::uint64_t;\n    using W=even_xor_detail::Wide;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(bits>64\
    \ || a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))\n \
    \       throw std::invalid_argument(\"invalid dyadic XOR convolution dimensions\"\
    );\n    std::vector<U> out(a.size());\n    if(a.empty() || bits==0) return out;\n\
    \    const auto shift=std::countr_zero(a.size());\n    const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;\n\
    \    if(!shift) { out[0]=(a[0]*b[0])&mask; return out; }\n    if(bits+shift<=64)\
    \ {\n        std::vector<U> x(a.begin(),a.end()), y(b.begin(),b.end());\n    \
    \    walsh_hadamard(x);\n        walsh_hadamard(y);\n        for(std::size_t i=0;i<x.size();++i)\
    \ x[i]*=y[i];\n        walsh_hadamard(x);\n        for(std::size_t i=0;i<x.size();++i)\
    \ out[i]=(x[i]>>shift)&mask;\n        return out;\n    }\n    std::vector<W> x(a.size()),y(b.size());\n\
    \    for(std::size_t i=0;i<a.size();++i) { x[i].lo=a[i]&mask; y[i].lo=b[i]&mask;\
    \ }\n    walsh_hadamard(x);\n    walsh_hadamard(y);\n    for(std::size_t i=0;i<x.size();++i)\
    \ x[i]=x[i]*y[i];\n    walsh_hadamard(x);\n    for(std::size_t i=0;i<x.size();++i)\n\
    \        out[i]=((x[i].lo>>shift)|(x[i].hi<<(64-shift)))&mask;\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/convolution/WalshHadamard.hpp
  isVerificationFile: false
  path: daily/convolution/EvenModXorConvolution.hpp
  requiredBy:
  - tests/daily_dyadic_field_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/EvenModXorConvolution.hpp
layout: document
title: "2 \u306E\u51AA\u3092\u6CD5\u3068\u3059\u308B XOR \u7573\u307F\u8FBC\u307F"
---

## 問題

長さ \(N\) が等しい二つの係数列と \(B\) が与えられる。各組の積を添字の XOR ごとに集計し、\(2^B\) を法とした結果を求める。

## API

`xor_convolution_power_of_two(a,b,bits=64)`

入力は等長の二つの `span<const uint64_t>`、出力は同じ長さの `vector<uint64_t>`。両方空なら空、空でなければ \(N\) は 2 の冪。
範囲外のビット数、長さ不一致、非空で2の冪でない長さは `std::invalid_argument`。
$B=64$ は符号なし64ビットの周回、$B=0$ は全項0。$B=0$ でも長さを検査してから結果の配列を作る。長さ1の積は定数時間。
\(2^B\) では \(N\) の逆元を使えないため、\(2^{B+\log_2 N}\) 以上の作業精度を確保してから \(N\) で割る。

## 計算量

時間 $O(N\log N)$（$N\ge2$）。$B=0$ では結果配列の作成だけで $O(N)$、空入力は $O(1)$。領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/convolution/EvenModXorConvolution.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> a{7,4}, b{3,2};
    const std::vector<std::uint64_t> expected{5,2};
    assert(eez::daily::xor_convolution_power_of_two(a,b,3)==expected);
}
~~~
