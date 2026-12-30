---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCapacityExpeditions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCapacityExpeditions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedCapacityExpeditions.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCapacityExpeditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCapacityExpeditions.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct WorkExpedition {\n  int worker, l,\
    \ r;\n};\ninline std::optional<std::vector<WorkExpedition>>\nordered_capacity_expeditions(const\
    \ std::vector<int> &a,\n                             const std::vector<std::pair<int,\
    \ int>> &workers) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (workers.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many workers\");\n  }\n  int n = (int)a.size();\n  std::vector<std::pair<int,\
    \ int>> best(n + 1, {-1, -1});\n  for (int x : a) {\n    if (x < 0) {\n      throw\
    \ std::invalid_argument(\"negative load\");\n    }\n  }\n  for (int j = 0; j <\
    \ (int)workers.size(); ++j) {\n    auto [power, c] = workers[j];\n    if (power\
    \ < 0 || c < 1) {\n      throw std::invalid_argument(\"invalid worker\");\n  \
    \  }\n    int k = std::min(n, c);\n    best[k] = std::max(best[k], std::pair<int,\
    \ int>{power, j});\n  }\n  for (int k = n - 1; k > 0; --k) {\n    best[k] = std::max(best[k],\
    \ best[k + 1]);\n  }\n  std::vector<WorkExpedition> out;\n  for (int l = 0; l\
    \ < n;) {\n    int r = l, peak = 0;\n    while (r < n) {\n      int v = std::max(peak,\
    \ a[r]);\n      if (v > best[r - l + 1].first) {\n        break;\n      }\n  \
    \    peak = v;\n      ++r;\n    }\n    if (r == l) {\n      return std::nullopt;\n\
    \    }\n    out.push_back({best[r - l].second, l, r});\n    l = r;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedCapacityExpeditions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedCapacityExpeditions.hpp
layout: document
title: "\u4E00\u65E5\u306E\u6700\u5927\u8CA0\u8377\u3068\u4EF6\u6570\u4E0A\u9650\u304C\
  \u62C5\u5F53\u8005\u3054\u3068\u306B\u9055\u3046\u4F5C\u696D\u3092\u8A70\u3081\u308B"
---

順序付きの非負整数列と、選択候補ごとの値上限・長さ上限が与えられる。各回に候補を1つ選び、最大値がその上限以下かつ長さがその上限以下の接頭辞を削除する。空列にする最少回数を求める。

## API

`eez::daily::ordered_capacity_expeditions(loads,workers)`

日ごとの担当者番号と担当区間。全て処理できなければ nullopt。 担当者は何日でも再利用可。負荷と能力は非負、件数上限は正。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedCapacityExpeditions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_capacity_expeditions({3,3,5},{ {3,2},{5,1} }); assert(p && p->size()==2);
}
~~~

## 成立する理由

必要な件数以上を扱える担当者の最大能力を件数別に後ろから集める。一日で可能な最長の先頭区間を取っても、他の計画の残りの日から済んだ仕事を除けるので、日数は増えない。

**関連問題：** [CF1257D](https://codeforces.com/contest/1257/problem/D)
