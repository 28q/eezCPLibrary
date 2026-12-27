---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentPackWaitingTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentPackWaitingTimes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IndependentPackWaitingTimes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentPackWaitingTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentPackWaitingTimes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<long double> independent_pack_waiting_times(const std::vector<int>\
    \ &percent,\n                                                               int\
    \ target) {\n  if (target < 0) {\n    throw std::invalid_argument(\"negative target\"\
    );\n  }\n  if (std::max<std::size_t>(percent.size(), std::size_t(target)) >\n\
    \      std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    dimension too large\");\n  }\n  int m = std::min(target, int(percent.size()));\n\
    \  std::vector<long double> p(m + 1);\n  p[0] = 1;\n  for (int x : percent) {\n\
    \    if (x < 0 || x > 100) {\n      throw std::invalid_argument(\"invalid percentage\"\
    );\n    }\n    if (!m) {\n      continue;\n    }\n    long double rate = x / 100.0L;\n\
    \    for (int j = m; j >= 1; --j) {\n      p[j] = (j == m ? p[j] : p[j] * (1 -\
    \ rate)) + p[j - 1] * rate;\n    }\n    p[0] *= 1 - rate;\n  }\n  long double\
    \ nonzero = 0;\n  for (int j = 1; j <= m; ++j) {\n    nonzero += p[j];\n  }\n\
    \  std::vector<long double> e(target + 1, 0);\n  for (int t = 1; t <= target;\
    \ ++t) {\n    if (nonzero == 0) {\n      e[t] = std::numeric_limits<long double>::infinity();\n\
    \      continue;\n    }\n    long double s = 1;\n    for (int j = 1; j < t &&\
    \ j <= m; ++j) {\n      s += p[j] * e[t - j];\n    }\n    e[t] = s / nonzero;\n\
    \  }\n  return e;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentPackWaitingTimes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentPackWaitingTimes.hpp
layout: document
title: "\u72EC\u7ACB\u306A\u30AB\u30FC\u30C9\u3092\u542B\u3080\u30D1\u30C3\u30AF\u304B\
  \u3089\u5FC5\u8981\u679A\u6570\u3092\u5F15\u304F\u307E\u3067\u306E\u671F\u5F85\u500B\
  \u6570"
---

各カードが当たりである確率が与えられる。同じ構成のパックを何度も開け、当たりの累計が $1,\ldots,T$ 枚に達するまでの期待開封数を求める。

## API

`eez::daily::independent_pack_waiting_times(percent,target)`

e[t] は t 枚以上集めるまでの期待値。0 枚は 0、当たり得ない正の目標なら正の無限大。 各確率は 0～100 の整数パーセント。パックの中・パック間で独立。明示的な賞金表から行動を選ぶ TargetCreditRoulette とは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+T)\min(N,T)+N+T)$ 時間、$O(N+T)$ 以下の空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentPackWaitingTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=independent_pack_waiting_times({50,100},2); assert(q[2]==1.5L);
}
~~~

## 成立する理由

パックの成功枚数分布を、上限 $T$ にまとめながら畳み込む。目標残数 $t$ の漸化式で成功 0 の項だけが自己参照なので、正の成功確率で割って取り除く。

**関連問題：** [ABC382E](https://atcoder.jp/contests/abc382/tasks/abc382_e)
