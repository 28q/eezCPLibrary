---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_64.cpp
    title: tests/sequence_transforms/range2_64.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAlphabetWordProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAlphabetWordProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingAlphabetWordProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAlphabetWordProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAlphabetWordProfile.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <bit>\nnamespace\
    \ eez::daily {\nstruct AlternatingAlphabetWords {\n  int total = 0;\n  std::vector<int>\
    \ ending;\n};\ninline AlternatingAlphabetWords alternating_alphabet_word_profile(std::uint64_t\
    \ n, int d) {\n  if (d < 0) {\n    throw std::invalid_argument(\"negative alphabet\
    \ size\");\n  }\n  constexpr int M = 1000000007;\n  AlternatingAlphabetWords out{n\
    \ == 0 ? 1 : 0, std::vector<int>(d)};\n  if (n == 0 || d == 0) {\n    return out;\n\
    \  }\n  if (n == 1) {\n    std::fill(out.ending.begin(), out.ending.end(), 1);\n\
    \    out.total = d % M;\n    return out;\n  }\n  if (d == 1) {\n    return out;\n\
    \  }\n  if (d == 2) {\n    out.ending = {1, 1};\n    out.total = 2;\n    return\
    \ out;\n  }\n  std::vector<int> v(d, 1);\n  auto e = n - 1;\n  if (static_cast<long\
    \ double>(e) <= static_cast<long double>(d) * d * std::bit_width(e)) {\n    std::vector<int>\
    \ next(d);\n    while (e--) {\n      int sum = 0;\n      for (int i = 0; i < d;\
    \ ++i) {\n        next[i] = sum;\n        sum += v[d - 1 - i];\n        if (sum\
    \ >= M) {\n          sum -= M;\n        }\n      }\n      v.swap(next);\n    }\n\
    \  } else {\n    using Matrix = std::vector<std::vector<int>>;\n    Matrix a(d,\
    \ std::vector<int>(d));\n    for (int i = 0; i < d; ++i) {\n      for (int j =\
    \ d - i; j < d; ++j) {\n        a[i][j] = 1;\n      }\n    }\n    while (e) {\n\
    \      if (e & 1) {\n        std::vector<int> y(d);\n        for (int i = 0; i\
    \ < d; ++i) {\n          for (int j = 0; j < d; ++j) {\n            y[i] = int((y[i]\
    \ + std::int64_t(a[i][j]) * v[j]) % M);\n          }\n        }\n        v.swap(y);\n\
    \      }\n      e >>= 1;\n      if (!e) {\n        break;\n      }\n      Matrix\
    \ b(d, std::vector<int>(d));\n      for (int i = 0; i < d; ++i) {\n        for\
    \ (int k = 0; k < d; ++k) {\n          if (a[i][k]) {\n            for (int j\
    \ = 0; j < d; ++j) {\n              b[i][j] = int((b[i][j] + std::int64_t(a[i][k])\
    \ * a[k][j]) % M);\n            }\n          }\n        }\n      }\n      a.swap(b);\n\
    \    }\n  }\n  for (int j = 0; j < d; ++j) {\n    out.ending[j] = (v[j] + v[d\
    \ - 1 - j]) % M;\n    out.total = (out.total + out.ending[j]) % M;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingAlphabetWordProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_64.cpp
  timestamp: '2026-12-28 17:50:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingAlphabetWordProfile.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u30A2\u30EB\u30D5\u30A1\u30D9\u30C3\u30C8\u4E0A\u306E\
  \u4EA4\u4E92\u5897\u6E1B\u8A9E\u3092\u672B\u5C3E\u5024\u5225\u306B\u6570\u3048\u308B"
---

長さ $N$ の列を $0,\ldots,D-1$ から重複を許して選ぶ。隣接値は異なり、連続3項が狭義単調にならない列の個数を末尾ごとに求める。

## API

`eez::daily::alternating_alphabet_word_profile(n,d)`

total と ending[j] を法1000000007で返す。空語は total=1 で末尾なし。N は uint64_t、D は非負。入力区間 [L,R] は D=R−L+1 に平行移動できる。

**計算量：** $N\ge2$ で $O(\min(ND,D^3\log N))$ 時間。逐次版は $O(D)$ 空間、行列版は $O(D^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingAlphabetWordProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto c=alternating_alphabet_word_profile(3,3); assert(c.total==10 && c.ending[1]==4);
}
~~~

## 成立する理由

最後が上昇した語だけを状態に取ると、下降した語の状態は値域を左右反転したものに一致する。次の末尾 j では先行する小さい値に終わる下降語の個数を総和する。短い長さでは累積和で更新し、長い長さは同じ固定行列を二乗して適用する。

**関連問題：** [LC3700](https://leetcode.com/problems/number-of-zigzag-arrays-ii/)
