---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformFillOrderExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformFillOrderExpectation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UniformFillOrderExpectation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformFillOrderExpectation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformFillOrderExpectation.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int uniform_fill_order_expectation(const std::vector<int> &a, int m, int\
    \ k) {\n  using I = std::int64_t;\n  constexpr int mod = 998244353;\n  if (m <=\
    \ 0 || m >= mod || k < 1 || std::size_t(k) > a.size()) {\n    throw std::invalid_argument(\"\
    invalid range or rank\");\n  }\n  if (a.size() >= std::size_t(mod)) {\n    throw\
    \ std::length_error(\"length reaches modulus\");\n  }\n  std::vector<int> f(m\
    \ + 1);\n  for (int x : a) {\n    if (x < 0 || x > m) {\n      throw std::invalid_argument(\"\
    value outside range\");\n    }\n    ++f[x];\n  }\n  int z = f[0];\n  std::vector<I>\
    \ choose(z + 1, 1), inv(z + 1), p(z + 1, 1), q(z + 1, 1);\n  if (z) {\n    inv[1]\
    \ = 1;\n  }\n  for (int i = 2; i <= z; ++i) {\n    inv[i] = (mod - I(mod / i)\
    \ * inv[mod % i] % mod) % mod;\n  }\n  for (int i = 1; i <= z; ++i) {\n    choose[i]\
    \ = choose[i - 1] * (z - i + 1) % mod * inv[i] % mod;\n  }\n  auto power = [&](I\
    \ x, int e) {\n    I v = 1;\n    for (; e; e >>= 1) {\n      if (e & 1) {\n  \
    \      v = v * x % mod;\n      }\n      x = x * x % mod;\n    }\n    return v;\n\
    \  };\n  I scale = power(power(m, mod - 2), z), answer = 0;\n  int lower = 0;\n\
    \  for (int v = 1; v <= m; ++v) {\n    int bound = k - 1 - lower;\n    if (bound\
    \ < 0) {\n      break;\n    }\n    for (int i = 1; i <= z; ++i) {\n      p[i]\
    \ = p[i - 1] * (v - 1) % mod;\n      q[i] = q[i - 1] * (m - v + 1) % mod;\n  \
    \  }\n    I s = 0;\n    for (int i = 0; i <= std::min(z, bound); ++i) {\n    \
    \  s = (s + choose[i] * p[i] % mod * q[z - i]) % mod;\n    }\n    answer = (answer\
    \ + s * scale) % mod;\n    lower += f[v];\n  }\n  return int(answer);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformFillOrderExpectation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformFillOrderExpectation.hpp
layout: document
title: "\u672A\u5B9A\u4F4D\u7F6E\u3092\u72EC\u7ACB\u4E00\u69D8\u306B\u57CB\u3081\u305F\
  \u5217\u306E\u9806\u4F4D\u5024\u306E\u671F\u5F85\u5024"
---

各要素が $1,\ldots,M$ または未定の列が与えられる。未定値をそれぞれ独立一様に補い、小さい順の $K$ 番目の値の期待値を求める。

## API

`eez::daily::uniform_fill_order_expectation(a,m,k)`

期待値を $998244353$ 上の剰余で返す。 未定記号は 0。$1\le K\le N<p$、$1\le M<p$、$p=998244353$。

**計算量：** 未定数 $Z$ に対し $O(N+M(Z+1)+\log p)$ 時間、$O(M+Z)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniformFillOrderExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(uniform_fill_order_expectation({0,2},2,2)==2);
}
~~~

## 成立する理由

正整数順位値の期待値は、各 $v$ について値が $v$ 以上となる確率の総和。既知の $v$ 未満の個数に、$Z$ 回の一様抽選で $v$ 未満となる二項分布を合わせ、個数が $K-1$ 以下の確率を取る。

**関連問題：** [ABC295E](https://atcoder.jp/contests/abc295/tasks/abc295_e)
