---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_27.cpp
    title: tests/sequence_transforms/range2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncomeConstrainedOffers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomeConstrainedOffers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IncomeConstrainedOffers.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomeConstrainedOffers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncomeConstrainedOffers.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct IncomeOfferResult {\n  std::int64_t\
    \ reward = 0, spent = 0;\n};\ninline IncomeOfferResult income_constrained_offers(const\
    \ std::vector<std::pair<int, int>> &a,\n                                     \
    \              int income) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (income\
    \ < 0) {\n    throw std::invalid_argument(\"negative income\");\n  }\n  using\
    \ I = std::int64_t;\n  I total = 0;\n  int fixed = -1;\n  bool same = true;\n\
    \  for (auto [c, h] : a) {\n    if (c < 0 || h < 0) {\n      throw std::invalid_argument(\"\
    negative offer\");\n    }\n    if (h > 0) {\n      if (fixed < 0) {\n        fixed\
    \ = h;\n      } else if (fixed != h) {\n        same = false;\n      }\n    }\n\
    \    total += h;\n  }\n  if (fixed < 0) {\n    return {};\n  }\n  if (same) {\n\
    \    std::priority_queue<int> buy;\n    I spent = 0;\n    for (int i = 0; i <\
    \ (int)a.size(); ++i) {\n      auto [c, h] = a[i];\n      if (!h) {\n        continue;\n\
    \      }\n      buy.push(c);\n      spent += c;\n      if (spent > static_cast<I>(i)\
    \ * income) {\n        spent -= buy.top();\n        buy.pop();\n      }\n    }\n\
    \    return {static_cast<I>(buy.size()) * fixed, spent};\n  }\n  if (total > 2000000)\
    \ {\n    throw std::length_error(\"combined rewards outside dense DP bound\");\n\
    \  }\n  const I inf = std::numeric_limits<I>::max();\n  std::vector<I> dp(static_cast<int>(total)\
    \ + 1, inf);\n  dp[0] = 0;\n  int top = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    auto [c, h] = a[i];\n    if (!h) {\n      continue;\n    }\n   \
    \ I allowed = static_cast<I>(i) * income;\n    for (int j = top; j >= 0; --j)\
    \ {\n      if (dp[j] <= allowed - c) {\n        dp[j + h] = std::min(dp[j + h],\
    \ dp[j] + c);\n      }\n    }\n    top += h;\n  }\n  for (int j = top; j >= 0;\
    \ --j) {\n    if (dp[j] != inf) {\n      return {j, dp[j]};\n    }\n  }\n  return\
    \ {};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncomeConstrainedOffers.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncomeConstrainedOffers.hpp
layout: document
title: "\u53CE\u5165\u306F\u7FCC\u671F\u304B\u3089\u4F7F\u3048\u308B\u5834\u5408\u306E\
  \u6642\u7CFB\u5217\u8CFC\u5165\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
---

資金零で始まり、各期に一度だけ提示される品を買うか見送る。毎期末に同じ収入を得る。借入なしで実現できる総報酬の最大値を求める。

## API

`eez::daily::income_constrained_offers(offers,income)`

最大報酬と、同じ報酬なら最少の支払額。 各組は (価格,報酬) の非負 int、収入も非負。正報酬がすべて同じなら巨大件数にも対応。それ以外は報酬総和 $H\le 2\cdot10^6$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 同一正報酬なら $O(N\log N)$ 時間・$O(N)$ 空間。それ以外は $O(NH)$ 時間、$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IncomeConstrainedOffers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=income_constrained_offers({ {2,5},{3,1},{6,4} },3); assert(p.reward==4 && p.spent==6);
}
~~~

## 成立する理由

一般の場合は報酬合計別に最小の既支払額を持ち、今期までに実際に受領した収入を超えない購入だけを追加する。同一報酬なら個数最大化となる。各期の候補を追加し、予算を越えたら選択済みの最高額を一件除くと、最多個数とその最少費用を保つ。

**関連問題：** [CF1974E](https://codeforces.com/contest/1974/problem/E)
