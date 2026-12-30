---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HalfThresholdRemovalRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfThresholdRemovalRounds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HalfThresholdRemovalRounds.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfThresholdRemovalRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HalfThresholdRemovalRounds.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct HalfThresholdRemovalPlan {\n  int rounds, individual;\n};\ninline HalfThresholdRemovalPlan\
    \ half_threshold_removal_rounds(std::vector<int> a, int k) {\n  if (a.size() >\
    \ std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    too many heights\");\n  }\n  int n = int(a.size());\n  if (k < 0 || k > n) {\n\
    \    throw std::invalid_argument(\"invalid removal budget\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ height\");\n    }\n  }\n  std::sort(a.begin(), a.end());\n  std::vector<int>\
    \ p(n), v(n + 1);\n  int l = 0;\n  for (int i = 0; i < n; ++i) {\n    while (l\
    \ < i && a[l] <= a[i] / 2) {\n      ++l;\n    }\n    p[i] = l;\n    v[i + 1] =\
    \ i + 1;\n  }\n  int t = 0;\n  while (v[n] > k) {\n    std::vector<int> w(n +\
    \ 1);\n    for (int i = 1; i <= n; ++i) {\n      w[i] = std::min(w[i - 1] + 1,\
    \ v[p[i - 1]]);\n    }\n    v.swap(w);\n    ++t;\n  }\n  return {t, v[n]};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HalfThresholdRemovalRounds.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HalfThresholdRemovalRounds.hpp
layout: document
title: "\u9AD8\u3005 K \u70B9\u306E\u4E8B\u524D\u524A\u9664\u5F8C\u306B\u6700\u5927\
  \u5024\u306E\u534A\u5206\u3092\u8D85\u3048\u308B\u9805\u3092\u4E00\u6589\u524A\u9664\
  \u3059\u308B\u6700\u5C0F\u56DE\u6570"
---

正整数列からまず高々 K 個を個別に削除する。次に残存最大値 H の半分より大きい項を一斉に削除する操作を空列になるまで繰り返す。一斉削除回数を最小化し、同率なら事前削除数を最小化する。

## API

`eez::daily::half_threshold_removal_rounds(heights,k)`

{ラウンド数,個別除去数} の辞書式最小値を返す。 $0\le K\le N$、高さは正 int。空列の結果は {0,0}。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大高を $H$ として $O(N\log N+N\log H)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/HalfThresholdRemovalRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=half_threshold_removal_rounds({1,2,8},1); assert(q.rounds==2 && q.individual==1);
}
~~~

## 成立する理由

昇順にすると最大を個別に消すか、それを残して一回で半分超をまとめて消すかの二択。使えるラウンド数ごとに必要な個別除去数を求める。先取り無しでも毎回残存最大が半分以下になる。

**関連問題：** [ABC203F](https://atcoder.jp/contests/abc203/tasks/abc203_f)
