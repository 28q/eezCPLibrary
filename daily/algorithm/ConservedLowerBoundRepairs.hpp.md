---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConservedLowerBoundRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConservedLowerBoundRepairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConservedLowerBoundRepairs.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConservedLowerBoundRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConservedLowerBoundRepairs.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ConservedLowerBoundPlan {\n  std::vector<int>\
    \ values, changed;\n};\ninline std::optional<ConservedLowerBoundPlan>\nconserved_lower_bound_repairs(const\
    \ std::vector<int> &a, const std::vector<int> &lower) {\n  using I = std::int64_t;\n\
    \  if (a.size() != lower.size()) {\n    throw std::invalid_argument(\"length mismatch\"\
    );\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<I,\
    \ int>> donors;\n  ConservedLowerBoundPlan q{a, {}};\n  I deficit = 0;\n  for\
    \ (int i = 0; i < int(a.size()); ++i) {\n    I d = I(a[i]) - lower[i];\n    if\
    \ (d < 0) {\n      deficit -= d;\n      q.values[i] = lower[i];\n      q.changed.push_back(i);\n\
    \    } else if (d > 0) {\n      donors.emplace_back(d, i);\n    }\n  }\n  std::sort(donors.rbegin(),\
    \ donors.rend());\n  for (auto [available, i] : donors) {\n    if (!deficit) {\n\
    \      break;\n    }\n    I spent = std::min(available, deficit);\n    q.values[i]\
    \ = int(I(a[i]) - spent);\n    q.changed.push_back(i);\n    deficit -= spent;\n\
    \  }\n  if (deficit) {\n    return std::nullopt;\n  }\n  std::sort(q.changed.begin(),\
    \ q.changed.end());\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConservedLowerBoundRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConservedLowerBoundRepairs.hpp
layout: document
title: "\u7DCF\u548C\u3092\u4FDD\u3061\u306A\u304C\u3089\u5404\u4E0B\u9650\u3092\u6E80\
  \u305F\u3059\u305F\u3081\u306E\u5909\u66F4\u70B9\u3092\u6700\u5C11\u306B\u3059\u308B"
---

元の整数列 $A$ と位置ごとの下限 $B$ に対し、総和を $A$ と等しく保ち、全要素を $B_i$ 以上にする。元と異なる位置の数を最小化する。

## API

`eez::daily::conserved_lower_bound_repairs(a,lower)`

可能なら完成値列と変更添字、不可能なら nullopt。 負の入力も可。変更添字は 0 始まり昇順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConservedLowerBoundRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=conserved_lower_bound_repairs({0,8,4},{5,2,4}); assert(q && q->changed.size()==2 && q->values[1]==3);
}
~~~

## 成立する理由

不足位置は必ず変える。余剰位置を一つ使うとその下限までしか払い出せないので、供給可能量が大きい順に不足が埋まるまで選ぶのが最少。最後の一つから必要分だけ引けば総和は保たれる。

**関連問題：** [KEYENCE2019C](https://atcoder.jp/contests/keyence2019/tasks/keyence2019_c)
