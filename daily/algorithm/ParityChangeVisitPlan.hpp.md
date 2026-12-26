---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParityChangeVisitPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityChangeVisitPlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ParityChangeVisitPlan.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityChangeVisitPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityChangeVisitPlan.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ParityVisitPlan {\n  std::int64_t score = 0;\n  std::vector<int>\
    \ visits;\n};\ninline ParityVisitPlan parity_change_visit_plan(const std::vector<int>\
    \ &a, int toll) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (toll\
    \ < 0) {\n    throw std::invalid_argument(\"negative toll\");\n  }\n  if (a.empty())\
    \ {\n    return {};\n  }\n  using I = std::int64_t;\n  int n = (int)a.size();\n\
    \  std::array<int, 2> end{-1, -1};\n  std::vector<int> prev(n, -1);\n  std::vector<I>\
    \ score(n);\n  score[0] = a[0];\n  end[static_cast<unsigned>(a[0]) & 1U] = 0;\n\
    \  int top = 0;\n  for (int i = 1; i < n; ++i) {\n    int b = static_cast<unsigned>(a[i])\
    \ & 1U;\n    int s = end[b], o = end[1 - b];\n    int p = s;\n    if (s < 0 ||\
    \ (o >= 0 && score[o] - toll > score[s])) {\n      p = o;\n    }\n    score[i]\
    \ = score[p] + a[i] - (p == o ? toll : 0);\n    prev[i] = p;\n    if (s < 0 ||\
    \ score[i] > score[s]) {\n      end[b] = i;\n    }\n    if (score[i] > score[top])\
    \ {\n      top = i;\n    }\n  }\n  ParityVisitPlan plan;\n  plan.score = score[top];\n\
    \  for (int i = top; i >= 0; i = prev[i]) {\n    plan.visits.push_back(i);\n \
    \ }\n  std::reverse(plan.visits.begin(), plan.visits.end());\n  return plan;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParityChangeVisitPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParityChangeVisitPlan.hpp
layout: document
title: "\u524D\u65B9\u3060\u3051\u3092\u8A2A\u308C\u5076\u5947\u3092\u5207\u308A\u66FF\
  \u3048\u308B\u305F\u3073\u8AB2\u91D1\u3055\u308C\u308B\u6700\u9AD8\u5F97\u70B9"
---

整数列の先頭から始め、その後は大きな添字へ好きに飛べる。訪問点の値を得るが、直前と偶奇が異なる移動には固定の費用がかかる。最高得点の道順を求める。

## API

`eez::daily::parity_change_visit_plan(a,toll)`

到達できる最大得点と、飛び先を含む訪問添字列。 費用は非負の int。各値は任意の int。空入力では得点零。非空なら先頭訪問は必須。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParityChangeVisitPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parity_change_visit_plan({2,3,6,1,9,2},5); assert(p.score==13);
}
~~~

## 成立する理由

最後に訪れた値の偶奇の二状態だけを記憶する。各点で同じ偶奇の最良値、または逆の偶奇の最良値から費用を引いたもののうち、大きい方を親にする。いつでも訪問を打ち切れる。

**関連問題：** [LC2786](https://leetcode.com/problems/visit-array-positions-to-maximize-score/)
