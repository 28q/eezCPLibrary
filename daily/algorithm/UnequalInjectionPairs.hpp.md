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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalInjectionPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalInjectionPairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UnequalInjectionPairs.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalInjectionPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalInjectionPairs.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline int unequal_injection_pairs(int n,\
    \ int m) {\n  using I = std::int64_t;\n  constexpr int P = 1000000007;\n  if (n\
    \ < 0 || n > m || m >= P) {\n    throw std::invalid_argument(\"invalid injection\
    \ lengths\");\n  }\n  std::vector<int> fall(n + 1, 1), inv(n + 1);\n  if (n) {\n\
    \    inv[1] = 1;\n  }\n  for (int j = 1; j <= n; ++j) {\n    fall[j] = int(I(fall[j\
    \ - 1]) * (m - n + j) % P);\n    if (j >= 2) {\n      inv[j] = int(P - I(P / j)\
    \ * inv[P % j] % P);\n    }\n  }\n  I choose = 1, sum = 0;\n  for (int j = 0;\
    \ j <= n; ++j) {\n    sum = (sum + (j % 2 ? -1 : 1) * choose * fall[n - j]) %\
    \ P;\n    if (j < n) {\n      choose = choose * (n - j) % P * inv[j + 1] % P;\n\
    \    }\n  }\n  return int((sum + P) % P * fall[n] % P);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnequalInjectionPairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnequalInjectionPairs.hpp
layout: document
title: "\u5404\u5217\u5185\u306B\u91CD\u8907\u304C\u306A\u304F\u5BFE\u5FDC\u4F4D\u7F6E\
  \u3082\u7570\u306A\u308B\u4E8C\u5217\u306E\u7D44\u6570\u3092\u6C42\u3081\u308B"
---

$M$ 種類から長さ $N$ の列を二つ選ぶ。各列内では値を重複させず、すべての対応位置が異なるような順序付きの組数を求める。

## API

`eez::daily::unequal_injection_pairs(n,m)`

法 $10^9+7$ の個数。値をすべて使わない $N<M$ にも対応する。 $0\le N\le M<10^9+7$。$N=0$ なら空列の組が 1 通り。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequalInjectionPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unequal_injection_pairs(2,3)==18);
}
~~~

## 成立する理由

一列目は下降階乗通り。二列目で一致を強制した $j$ 位置を選ぶと、残りは $M-j$ 色から $N-j$ 個の単射で埋まる。その寄与を一致事象の包除で足す。

**関連問題：** [ABC172E](https://atcoder.jp/contests/abc172/tasks/abc172_e)
