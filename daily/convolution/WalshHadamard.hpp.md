---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/convolution/EvenModXorConvolution.hpp
    title: "2 \u306E\u51AA\u3092\u6CD5\u3068\u3059\u308B XOR \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/daily_dyadic_field_and_cover.cpp
    title: tests/daily_dyadic_field_and_cover.cpp
  - icon: ':warning:'
    path: tests/daily_math_complements.cpp
    title: tests/daily_math_complements.cpp
  - icon: ':warning:'
    path: tests/daily_periodic_and_radial.cpp
    title: tests/daily_periodic_and_radial.cpp
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/WalshHadamard.hpp
  bundledCode: "#line 2 \"daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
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
    \    return a;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/WalshHadamard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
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
    \    return a;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/WalshHadamard.hpp
  requiredBy:
  - daily/convolution/EvenModXorConvolution.hpp
  - tests/daily_dyadic_field_and_cover.cpp
  - tests/daily_quadratic_rank_and_symmetric.cpp
  - tests/daily_periodic_and_radial.cpp
  - tests/daily_math_complements.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
documentation_of: daily/convolution/WalshHadamard.hpp
layout: document
title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
---

長さ $N=2^d$ の配列 $A,B$ に対し、$C_k=\sum_{i\oplus j=k}A_iB_j$ を求める。
添字の合成は通常の加算ではなくビット単位の XOR。

## API

- `walsh_hadamard(a)`：非正規化変換をその場で行う。2回適用すると元の $N$ 倍。空配列は何もしない。空でない長さが2のべき乗でなければ `std::invalid_argument`。
- `inverse_walsh_hadamard(a)`：変換後の値を $N$ で割って戻す。`static_cast<T>(a.size())` に対して `inv()` が呼べるなら、その逆元を一度だけ求めて掛ける。それ以外は `/` で各成分を割る。
- `xor_convolution(a,b)`：2配列の XOR 畳み込みを返す。長さは同じで、2のべき乗または0。異なる長さは `std::invalid_argument`。
- 整数上では配列長 $N$ と必要な中間値が型に収まること。逆変換の入力には全成分が正確に割り切れるものを使う。
  剰余型で通常の逆変換を使うには $N$ が可逆であること。法が $2^B$ の場合は専用の XOR 畳み込み（`EvenModXorConvolution`）も参照。

## 計算量

$N\ge2$ で $O(N\log N)$ 回の演算。変換は作業領域 $O(1)$、畳み込みは $O(N)$ 領域。正規化に `inv()` を使う場合、その逆元計算1回は別。

~~~cpp
#include <cassert>
#include "daily/convolution/WalshHadamard.hpp"
int main() {
    auto c = eez::daily::xor_convolution(std::vector{1LL,2LL}, std::vector{3LL,4LL});
    assert((c == std::vector{11LL,10LL}));
}
~~~
