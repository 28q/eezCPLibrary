---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceChangeBudgetProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceChangeBudgetProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubsequenceChangeBudgetProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceChangeBudgetProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceChangeBudgetProfile.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline\
    \ std::vector<int> subsequence_change_budget_profile(const std::vector<int> &a,\
    \ int k) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0 ||\
    \ k > int(a.size())) {\n    throw std::invalid_argument(\"invalid change budget\"\
    );\n  }\n  std::map<int, std::vector<int>> end;\n  std::vector<int> best(k + 1);\n\
    \  for (int x : a) {\n    auto &v = end.try_emplace(x, k + 1, 0).first->second;\n\
    \    for (int t = k; t >= 0; --t) {\n      v[t] = 1 + std::max(v[t], t ? best[t\
    \ - 1] : 0);\n      best[t] = std::max(best[t], v[t]);\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsequenceChangeBudgetProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsequenceChangeBudgetProfile.hpp
layout: document
title: "\u5024\u304C\u5207\u308A\u66FF\u308F\u308B\u56DE\u6570\u3092\u5236\u9650\u3057\
  \u305F\u6700\u9577\u90E8\u5206\u5217\u3092\u6C42\u3081\u308B"
---

整数列から添字の順に選ぶ。隣接して選んだ値が異なる箇所を高々 $j$ 個にしたときの最長長を、$j=0,\ldots,K$ ごとに求める。

## API

`eez::daily::subsequence_change_budget_profile(values,k)`

全予算の最適長を一つの DP で返す。 $0\le K\le N$。同じ値は切替にならない。空列の長さは 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 相異値数を $D$ として $O(N(\log(D+1)+K+1))$ 時間、$O((D+1)(K+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceChangeBudgetProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subsequence_change_budget_profile({1,2,1,1,3},2); assert(q.back()==4);
}
~~~

## 成立する理由

末尾の値・切替予算ごとに長さを保持する。同値の末尾へはそのまま追加でき、予算を一つ消費すれば別の値の全体最良から追加できる。直前も同値の場合は消費しなくても有効なので上限付きの最適値を損なわない。

**関連問題：** [LC3177](https://leetcode.com/problems/find-the-maximum-length-of-a-good-subsequence-ii/)
