---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSegmentSetCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSegmentSetCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TouchingSegmentSetCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSegmentSetCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSegmentSetCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> touching_segment_set_counts(int n, int kmax) {\n  using\
    \ I = std::int64_t;\n  constexpr int mod = 1000000007;\n  if (n < 0 || kmax <\
    \ 0) {\n    throw std::invalid_argument(\"negative size\");\n  }\n  if (kmax >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too many\
    \ output values\");\n  }\n  int k = std::min(kmax, std::max(0, n - 1));\n  std::vector<int>\
    \ ans(kmax + 1);\n  ans[0] = 1;\n  if (k == 0) {\n    return ans;\n  }\n  if (I(n)\
    \ + k - 1 >= mod) {\n    throw std::length_error(\"factorials exceed modulus\"\
    );\n  }\n  int m = n + k - 1;\n  std::vector<I> f(m + 1, 1), iv(m + 1);\n  for\
    \ (int i = 1; i <= m; ++i) {\n    f[i] = f[i - 1] * i % mod;\n  }\n  I x = f[m],\
    \ z = 1;\n  for (int p = mod - 2; p; p >>= 1) {\n    if (p & 1) {\n      z = z\
    \ * x % mod;\n    }\n    x = x * x % mod;\n  }\n  iv[m] = z;\n  for (int i = m;\
    \ i >= 1; --i) {\n    iv[i - 1] = iv[i] * i % mod;\n  }\n  for (int j = 1; j <=\
    \ k; ++j) {\n    ans[j] = int(f[n + j - 1] * iv[2 * j] % mod * iv[n - j - 1] %\
    \ mod);\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TouchingSegmentSetCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TouchingSegmentSetCounts.hpp
layout: document
title: "\u7AEF\u70B9\u306E\u5171\u6709\u3060\u3051\u3092\u8A31\u3059\u7DDA\u5206\u96C6\
  \u5408\u3092\u672C\u6570\u5225\u306B\u6570\u3048\u308B"
---

一直線に並ぶ $N$ 点から、両端が異なる線分を選ぶ。異なる線分の内部が重ならず、端点の共有は許すとき、選んだ本数ごとの集合数を求める。

## API

`eez::daily::touching_segment_set_counts(n,kmax)`

0 本から kmax 本までの件数を $10^9+7$ で割って返す。 $N,kmax\ge0$。空集合は 1 通り。$k=\min(kmax,N-1)>0$ なら $N+k-1<10^9+7$ が必要。

**計算量：** $O(N+K+\log p)$ 時間、$O(N+K)$ 空間。$K=kmax$, $p=10^9+7$。

## 使用例

~~~cpp
#include "daily/algorithm/TouchingSegmentSetCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=touching_segment_set_counts(4,3); assert(q==std::vector<int>({1,6,5,1}));
}
~~~

## 成立する理由

左から $a_1<b_1\le a_2<b_2\le\cdots$ と並べ、第 $j$ 線分の両端に $j-1$ を足す。$N+k-1$ 点から厳密に増加する $2k$ 点を選ぶこととの全単射なので、階乗表で各二項係数を得る。

**関連問題：** [LC1621](https://leetcode.com/problems/number-of-sets-of-k-non-overlapping-line-segments/)
