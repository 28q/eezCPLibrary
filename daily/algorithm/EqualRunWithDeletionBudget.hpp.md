---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunWithDeletionBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunWithDeletionBudget.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualRunWithDeletionBudget.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunWithDeletionBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunWithDeletionBudget.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct EqualRunDeletionPlan {\n  int kept, l, r, value;\n  std::vector<int>\
    \ removed;\n};\ninline EqualRunDeletionPlan equal_run_with_deletion_budget(const\
    \ std::vector<int> &a, int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative deletion budget\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<int,\
    \ std::vector<int>> p;\n  for (int i = 0; i < int(a.size()); ++i) {\n    p[a[i]].push_back(i);\n\
    \  }\n  EqualRunDeletionPlan q{0, 0, 0, 0, {}};\n  for (const auto &[val, ids]\
    \ : p) {\n    int l = 0;\n    for (int j = 0; j < int(ids.size()); ++j) {\n  \
    \    while (ids[j] - ids[l] - (j - l) > k) {\n        ++l;\n      }\n      int\
    \ size = j - l + 1;\n      auto edge = std::pair{ids[l], ids[j] + 1};\n      if\
    \ (size > q.kept || (size == q.kept && edge < std::pair{q.l, q.r})) {\n      \
    \  q.kept = size;\n        q.l = edge.first;\n        q.r = edge.second;\n   \
    \     q.value = val;\n      }\n    }\n  }\n  for (int i = q.l; i < q.r; ++i) {\n\
    \    if (a[i] != q.value) {\n      q.removed.push_back(i);\n    }\n  }\n  return\
    \ q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualRunWithDeletionBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualRunWithDeletionBudget.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u7570\u5024\u3092\u4E88\u7B97\u5185\u3067\u6D88\u3057\
  \u3066\u6700\u9577\u306E\u540C\u5024\u5217\u3092\u6B8B\u3059"
---

整数列の一つの連続区間を選び、高々 $K$ 個の要素を消して残りを一種類の値だけにする。消去後に残せる最大個数を求める。

## API

`eez::daily::equal_run_with_deletion_budget(values,k)`

最大個数、元区間、残す値、消す添字を返す。全体の最長部分列に対する編集距離とは異なる。 $K\ge0$、削除は区間内だけ。空列は空区間・長さ 0。同じ残存数なら元区間の端点を辞書順最小（両端に不要な異値を含めない）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualRunWithDeletionBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=equal_run_with_deletion_budget({1,3,2,3,1,3},3); assert(q.kept==3 && q.value==3);
}
~~~

## 成立する理由

同じ値の出現列で、最初から最後の添字間にある異値数は区間長から出現数を引けばよい。各値の出現列を尺取りし、左端を進めて異値数を予算内に収める。

**関連問題：** [LC2831](https://leetcode.com/problems/find-the-longest-equal-subarray/)
