---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDrawRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDrawRewards.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IncreasingDrawRewards.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDrawRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDrawRewards.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> increasing_draw_rewards(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  constexpr int m = 998244353;\n\
    \  if (a.empty() || a.size() >= m) {\n    throw std::invalid_argument(\"invalid\
    \ die\");\n  }\n  int n = int(a.size());\n  I inv = 1, b = n;\n  for (int e =\
    \ m - 2; e; e /= 2, b = b * b % m) {\n    if (e % 2) {\n      inv = inv * b %\
    \ m;\n    }\n  }\n  std::vector<int> v(n + 1);\n  I sum = 0;\n  for (int i = n\
    \ - 1; i >= 0; --i) {\n    sum = (sum + v[i + 1] + a[i]) % m;\n    if (sum < 0)\
    \ {\n      sum += m;\n    }\n    v[i] = int(sum * inv % m);\n  }\n  return v;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingDrawRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingDrawRewards.hpp
layout: document
title: "\u76F4\u524D\u3088\u308A\u5927\u304D\u3044\u76EE\u306E\u9593\u3060\u3051\u5F97\
  \u3089\u308C\u308B\u5831\u916C\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

$1,\ldots,N$ が一様に出るサイコロを繰り返し、目が直前の目以下なら終了する。厳密に大きな目には対応報酬を一度得る。初期の目ごとに将来の総報酬の期待値を求める。

## API

`eez::daily::increasing_draw_rewards(values)`

初期の目 $0,\ldots,N$ 別の期待値を法 998244353 で返す。初期が 0 の場合は一投目が常に有効。 列長 $1\le N<998244353$。報酬は符号付き int。番号 $y$ の値は values[y-1]。

**計算量：** $O(N)$ 時間、出力以外の追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingDrawRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=increasing_draw_rewards({7}); assert((q==std::vector<int>{7,0}));
}
~~~

## 成立する理由

初期の目 $i$ から継続する候補は $j>i$ のみで、それぞれ報酬と $j$ から先の期待値が加わる。候補の合計を降順に一つずつ更新すると各初期値を定数時間で処理できる。

**関連問題：** [ABC326E](https://atcoder.jp/contests/abc326/tasks/abc326_e)
