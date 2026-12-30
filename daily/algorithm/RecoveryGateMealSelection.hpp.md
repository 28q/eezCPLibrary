---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecoveryGateMealSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecoveryGateMealSelection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RecoveryGateMealSelection.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecoveryGateMealSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecoveryGateMealSelection.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RecoveryGateMeals {\n  std::int64_t\
    \ score;\n  std::vector<int> indices;\n};\ninline RecoveryGateMeals recovery_gate_meal_selection(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  constexpr I neg = std::numeric_limits<I>::min();\n  std::array<I,\
    \ 2> dp{0, neg};\n  std::vector<std::array<int, 2>> prev;\n  for (auto [type,\
    \ value] : a) {\n    if (type < 0 || type > 1) {\n      throw std::invalid_argument(\"\
    unknown meal\");\n    }\n    auto next = dp;\n    std::array<int, 2> codes{0,\
    \ 1};\n    for (int old = 0; old < 2; ++old) {\n      if (dp[old] != neg && (!type\
    \ || !old) && next[type] < dp[old] + value) {\n        next[type] = dp[old] +\
    \ value;\n        codes[type] = old + 2;\n      }\n    }\n    prev.push_back(codes);\n\
    \    dp = next;\n  }\n  int s = dp[1] > dp[0];\n  RecoveryGateMeals out{dp[s],\
    \ {}};\n  for (int i = int(a.size()) - 1; i >= 0; --i) {\n    int code = prev[i][s];\n\
    \    if (code >= 2) {\n      out.indices.push_back(i);\n    }\n    s = code %\
    \ 2;\n  }\n  std::reverse(out.indices.begin(), out.indices.end());\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecoveryGateMealSelection.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecoveryGateMealSelection.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u4E8C\u7A2E\u985E\u306E\u9805\u3067\u4E00\u65B9\u306E\
  \u9023\u7D9A\u9078\u629E\u3092\u7981\u6B62\u3059\u308B\u6700\u5927\u90E8\u5206\u5217\
  \u548C"
---

時系列の二種類の値から任意の部分列を選ぶ。一方の種類を選んだ後、次に同じ種類を選ぶまでにはもう一方の種類を少なくとも1つ選ばなければならない。選択値の総和を最大化する。

## API

`eez::daily::recovery_gate_meal_selection(items)`

最大価値と、それを達成する料理の添字の列を返す。 各項は {種別,価値}。0 は回復、1 は要注意、価値は任意の int。何も取らなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、復元込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RecoveryGateMealSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=recovery_gate_meal_selection({ {1,5},{1,9},{0,-1},{1,4} }); assert(p.score==12);
}
~~~

## 成立する理由

各料理の直前・直後で注意状態か通常状態かだけを記録する。見送りは状態を残し、回復はどちらからも通常へ、要注意は通常からだけ注意状態へ進める。各状態で最大値と直前の選択を残す。

**関連問題：** [ABC306D](https://atcoder.jp/contests/abc306/tasks/abc306_d)
