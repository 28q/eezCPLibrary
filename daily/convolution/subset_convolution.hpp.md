---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/SetSeries.hpp
    title: "\u96C6\u5408\u3079\u304D\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5408\u6210\u30FB\u3079\u304D\u5C04\u5F71\u3068\u96C6\u5408\u5206\u5272"
  - icon: ':warning:'
    path: tests/daily_fps_enumeration.cpp
    title: tests/daily_fps_enumeration.cpp
  - icon: ':warning:'
    path: tests/subset_convolution.cpp
    title: tests/subset_convolution.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/subset_convolution.hpp
  bundledCode: "#line 2 \"daily/convolution/subset_convolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// h[S] = sum_{T subset S} f[T] *\
    \ g[S ^ T], in that multiplication order.\n// Tables index subsets by bitmask.\
    \ Equal empty tables return an empty table.\n// F is a ring (zero F(0), +=, -=,\
    \ *) and need not have commutative multiplication.\ntemplate<class F>\nstd::vector<F>\
    \ subset_convolution(const std::vector<F>& f, const std::vector<F>& g) {\n   \
    \ using Size = std::size_t;\n    const Size m = f.size();\n    if (m != g.size()\
    \ || (m && !std::has_single_bit(m)))\n        throw std::invalid_argument(\"expected\
    \ equal power-of-two table sizes\");\n    if (!m) return {};\n    const int n\
    \ = std::bit_width(m) - 1, stride = n + 1;\n    std::vector<F> a, b;\n    if (m\
    \ > a.max_size() / stride) throw std::length_error(\"subset table too large\"\
    );\n    a.assign(m * stride, F(0));\n    b.assign(m * stride, F(0));\n    std::vector<unsigned\
    \ char> rank(m);\n    for (Size s = 0; s < m; ++s) {\n        rank[s] = std::popcount(s);\n\
    \        a[s * stride + rank[s]] = f[s];\n        b[s * stride + rank[s]] = g[s];\n\
    \    }\n\n    auto blocks = [&](auto op) {\n        for (Size h = 1; h < m; h\
    \ *= 2)\n            for (Size base = 0; base < m; base += 2 * h)\n          \
    \      for (Size s = base; s < base + h; ++s) op(s, s + h);\n    };\n    blocks([&](Size\
    \ s, Size t) {\n        const Size i = s * stride, j = t * stride;\n        for\
    \ (int r = 0; r <= rank[s]; ++r) {\n            a[j + r] += a[i + r];\n      \
    \      b[j + r] += b[i + r];\n        }\n    });\n\n    // High-to-low ranks let\
    \ products overwrite a. Ranks below |s| will not\n    // contribute to any final\
    \ answer at a superset of s.\n    for (Size s = 0; s < m; ++s) {\n        const\
    \ Size i = s * stride;\n        const int p = rank[s];\n        for (int r = std::min(n,\
    \ 2 * p); r >= p; --r) {\n            F sum(0);\n            for (int j = r -\
    \ p; j <= p; ++j) sum += a[i + j] * b[i + r - j];\n            a[i + r] = sum;\n\
    \        }\n    }\n    blocks([&](Size s, Size t) {\n        const Size i = s\
    \ * stride, j = t * stride;\n        for (int r = rank[t]; r <= std::min(n, 2\
    \ * int(rank[s])); ++r)\n            a[j + r] -= a[i + r];\n    });\n\n    std::vector<F>\
    \ result(m, F(0));\n    for (Size s = 0; s < m; ++s) result[s] = a[s * stride\
    \ + rank[s]];\n    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/subset_convolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// h[S] = sum_{T subset S} f[T] *\
    \ g[S ^ T], in that multiplication order.\n// Tables index subsets by bitmask.\
    \ Equal empty tables return an empty table.\n// F is a ring (zero F(0), +=, -=,\
    \ *) and need not have commutative multiplication.\ntemplate<class F>\nstd::vector<F>\
    \ subset_convolution(const std::vector<F>& f, const std::vector<F>& g) {\n   \
    \ using Size = std::size_t;\n    const Size m = f.size();\n    if (m != g.size()\
    \ || (m && !std::has_single_bit(m)))\n        throw std::invalid_argument(\"expected\
    \ equal power-of-two table sizes\");\n    if (!m) return {};\n    const int n\
    \ = std::bit_width(m) - 1, stride = n + 1;\n    std::vector<F> a, b;\n    if (m\
    \ > a.max_size() / stride) throw std::length_error(\"subset table too large\"\
    );\n    a.assign(m * stride, F(0));\n    b.assign(m * stride, F(0));\n    std::vector<unsigned\
    \ char> rank(m);\n    for (Size s = 0; s < m; ++s) {\n        rank[s] = std::popcount(s);\n\
    \        a[s * stride + rank[s]] = f[s];\n        b[s * stride + rank[s]] = g[s];\n\
    \    }\n\n    auto blocks = [&](auto op) {\n        for (Size h = 1; h < m; h\
    \ *= 2)\n            for (Size base = 0; base < m; base += 2 * h)\n          \
    \      for (Size s = base; s < base + h; ++s) op(s, s + h);\n    };\n    blocks([&](Size\
    \ s, Size t) {\n        const Size i = s * stride, j = t * stride;\n        for\
    \ (int r = 0; r <= rank[s]; ++r) {\n            a[j + r] += a[i + r];\n      \
    \      b[j + r] += b[i + r];\n        }\n    });\n\n    // High-to-low ranks let\
    \ products overwrite a. Ranks below |s| will not\n    // contribute to any final\
    \ answer at a superset of s.\n    for (Size s = 0; s < m; ++s) {\n        const\
    \ Size i = s * stride;\n        const int p = rank[s];\n        for (int r = std::min(n,\
    \ 2 * p); r >= p; --r) {\n            F sum(0);\n            for (int j = r -\
    \ p; j <= p; ++j) sum += a[i + j] * b[i + r - j];\n            a[i + r] = sum;\n\
    \        }\n    }\n    blocks([&](Size s, Size t) {\n        const Size i = s\
    \ * stride, j = t * stride;\n        for (int r = rank[t]; r <= std::min(n, 2\
    \ * int(rank[s])); ++r)\n            a[j + r] -= a[i + r];\n    });\n\n    std::vector<F>\
    \ result(m, F(0));\n    for (Size s = 0; s < m; ++s) result[s] = a[s * stride\
    \ + rank[s]];\n    return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/subset_convolution.hpp
  requiredBy:
  - tests/subset_convolution.cpp
  - tests/daily_fps_enumeration.cpp
  - daily/fps/SetSeries.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
documentation_of: daily/convolution/subset_convolution.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u7573\u307F\u8FBC\u307F"
---

集合を二つの互いに素な部分集合に分ける DP を一括で計算する。
要素に 0 始まりの番号を付け、集合をビットマスクで表す。

## API

```cpp
#include "daily/convolution/subset_convolution.hpp"
using eez::daily::subset_convolution;
```

- `subset_convolution(f, g)` は同じ長さの二つの `std::vector<F>` を受け取り、
  同じ長さの結果を返す。マスク $S$ の結果は
  $h[S] = \sum_{T\subseteq S} f[T]g[S\setminus T]$。
- 長さは $2^n$。長さ 1 は積、両方空なら空。
  長さ不一致や正の非 2 冪長は `std::invalid_argument`。
- `F` は環のように加減乗算ができる型。`F(0)`、`+=`、`-=`、`*` が必要。
  乗算の順は `f` の項が左、`g` の項が右。乗算に可換性は不要。
  整数型を渡す場合は、途中の値も含めオーバーフローしないこと。

```cpp
#include "daily/convolution/subset_convolution.hpp"

int main() {
    const std::vector<int> f{1, 2, 3, 4};
    const std::vector<int> g{0, 5, 6, 7};
    const auto h = eez::daily::subset_convolution(f, g);
    return h[3] == 34 ? 0 : 1;
}
```

### 原理と計算量

部分集合の大きさごとにゼータ変換し、サイズを次数として積を取る。
メビウス反転で和集合を $S$ に限定し、次数 $|S|$ の項だけを取れば
二つの部分集合が重なる項は除かれる。

$n$ 要素に対して $O(n^2 2^n)$ 回の環演算、
補助空間は $O(n 2^n)$ 要素。長さ $2^n$ の表だけでなく、
各マスクの各サイズに対応する作業領域が必要。
