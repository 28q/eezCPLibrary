---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedDrawDistinctTypes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedDrawDistinctTypes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WeightedDrawDistinctTypes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedDrawDistinctTypes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedDrawDistinctTypes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> weighted_draw_distinct_types(const std::vector<int> &a,\
    \ int k, int cap) {\n  using I = std::int64_t;\n  constexpr int M = 998244353;\n\
    \  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many weights\");\n  }\n  if (k < 0 || k > 300 || cap\
    \ < 0 || cap > std::min(k, int(a.size()))) {\n    throw std::invalid_argument(\"\
    invalid draws or support cap\");\n  }\n  I total = 0;\n  for (int x : a) {\n \
    \   if (x < 0) {\n      throw std::invalid_argument(\"negative weight\");\n  \
    \  }\n    total = (total + x) % M;\n  }\n  if (!total) {\n    throw std::invalid_argument(\"\
    zero or noninvertible weight sum\");\n  }\n  auto pow = [](I a, int e) {\n   \
    \ I z = 1;\n    for (; e; e /= 2, a = a * a % M) {\n      if (e % 2) {\n     \
    \   z = z * a % M;\n      }\n    }\n    return z;\n  };\n  std::vector<int> inv(k\
    \ + 1), f(k + 1, 1);\n  if (k) {\n    inv[1] = 1;\n  }\n  for (int i = 1; i <=\
    \ k; ++i) {\n    if (i > 1) {\n      inv[i] = int(M - I(M / i) * inv[M % i] %\
    \ M);\n    }\n    f[i] = int(I(f[i - 1]) * i % M);\n  }\n  std::vector<std::vector<int>>\
    \ v(cap + 1, std::vector<int>(k + 1));\n  v[0][0] = 1;\n  int done = 0;\n  for\
    \ (int x : a) {\n    if (!x) {\n      continue;\n    }\n    std::vector<I> contrib(k\
    \ + 1, 1);\n    for (int t = 1; t <= k; ++t) {\n      contrib[t] = contrib[t -\
    \ 1] * x % M * inv[t] % M;\n    }\n    for (int j = std::min(++done, cap); j >=\
    \ 1; --j) {\n      for (int t = 1; t <= k; ++t) {\n        for (int r = 0; r <=\
    \ k - t; ++r) {\n          if (v[j - 1][r]) {\n            v[j][r + t] = int((v[j][r\
    \ + t] + v[j - 1][r] * contrib[t]) % M);\n          }\n        }\n      }\n  \
    \  }\n  }\n  I norm = I(f[k]) * pow(pow(total, M - 2), k) % M;\n  std::vector<int>\
    \ out(cap + 1);\n  for (int j = 0; j <= cap; ++j) {\n    out[j] = int(v[j][k]\
    \ * norm % M);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedDrawDistinctTypes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedDrawDistinctTypes.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u5FA9\u5143\u62BD\u51FA\u3067\u51FA\u73FE\u3059\u308B\
  \u7A2E\u985E\u6570\u306E\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

各種類の非負整数重みが与えられる。重みに比例して独立に $K$ 回選ぶとき、異なる種類が各個数現れる確率を求める。

## API

`eez::daily::weighted_draw_distinct_types(weights,k,cap)`

指定した種類数上限までの確率を法 998244353 で返す。上限を超える確率は含まない。 重み和は正で法の倍数ではない。$0\le cap\le\min(N,K)$、$0\le K\le300$。$K=0$ の分布は {1}。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(cap+1)(K+1)^2)$ 時間、$O((cap+1)(K+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedDrawDistinctTypes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=weighted_draw_distinct_types({1,1},2,2); assert(q[1]==499122177 && q[2]==499122177);
}
~~~

## 成立する理由

種類ごとに使う回数 $t$ を選び、重みの $t$ 乗を $t!$ で割って積に寄与させる。最後に $K!$ を掛けると各出現順序を数え、総重みの $K$ 乗で割ると確率になる。

**関連問題：** [ABC243F](https://atcoder.jp/contests/abc243/tasks/abc243_f)
