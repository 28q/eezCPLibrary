---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_15.cpp
    title: tests/sequence_transforms/range2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LinearPromotionSavings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinearPromotionSavings.hpp
  bundledCode: "#line 2 \"daily/algorithm/LinearPromotionSavings.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinearPromotionSavings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinearPromotionSavings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PromotionPlan\
    \ {\n  std::int64_t days;\n  int final_grade;\n  std::vector<std::int64_t> work;\n\
    };\ninline PromotionPlan linear_promotion_savings(const std::vector<int> &a,\n\
    \                                              const std::vector<int> &fees, int\
    \ target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty() || a.size() - 1 != fees.size() || target <\
    \ 0 ||\n      !std::is_sorted(a.begin(), a.end()) || a[0] <= 0) {\n    throw std::invalid_argument(\"\
    invalid wage ladder\");\n  }\n  for (int f : fees) {\n    if (f < 0) {\n     \
    \ throw std::invalid_argument(\"negative fee\");\n    }\n  }\n  L time = 0, cash\
    \ = 0, best = std::numeric_limits<L>::max(), last = 0;\n  int chosen = 0, n =\
    \ (int)a.size();\n  std::vector<L> work(n);\n  auto need = [](L c, int pay, int\
    \ rate) { return c >= pay ? L(0) : (pay - c + rate - 1) / rate; };\n  for (int\
    \ i = 0; i < n; ++i) {\n    L more = need(cash, target, a[i]);\n    if (time +\
    \ more < best) {\n      best = time + more;\n      chosen = i;\n      last = more;\n\
    \    }\n    if (i + 1 < n) {\n      L t = need(cash, fees[i], a[i]);\n      work[i]\
    \ = t;\n      time += t + 1;\n      cash += t * a[i] - fees[i];\n    }\n  }\n\
    \  work.resize(chosen + 1);\n  work.back() = last;\n  return {best, chosen, work};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinearPromotionSavings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinearPromotionSavings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PromotionPlan\
    \ {\n  std::int64_t days;\n  int final_grade;\n  std::vector<std::int64_t> work;\n\
    };\ninline PromotionPlan linear_promotion_savings(const std::vector<int> &a,\n\
    \                                              const std::vector<int> &fees, int\
    \ target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty() || a.size() - 1 != fees.size() || target <\
    \ 0 ||\n      !std::is_sorted(a.begin(), a.end()) || a[0] <= 0) {\n    throw std::invalid_argument(\"\
    invalid wage ladder\");\n  }\n  for (int f : fees) {\n    if (f < 0) {\n     \
    \ throw std::invalid_argument(\"negative fee\");\n    }\n  }\n  L time = 0, cash\
    \ = 0, best = std::numeric_limits<L>::max(), last = 0;\n  int chosen = 0, n =\
    \ (int)a.size();\n  std::vector<L> work(n);\n  auto need = [](L c, int pay, int\
    \ rate) { return c >= pay ? L(0) : (pay - c + rate - 1) / rate; };\n  for (int\
    \ i = 0; i < n; ++i) {\n    L more = need(cash, target, a[i]);\n    if (time +\
    \ more < best) {\n      best = time + more;\n      chosen = i;\n      last = more;\n\
    \    }\n    if (i + 1 < n) {\n      L t = need(cash, fees[i], a[i]);\n      work[i]\
    \ = t;\n      time += t + 1;\n      cash += t * a[i] - fees[i];\n    }\n  }\n\
    \  work.resize(chosen + 1);\n  work.back() = last;\n  return {best, chosen, work};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LinearPromotionSavings.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LinearPromotionSavings.hpp
layout: document
title: "\u6642\u523B\u3054\u3068\u306E\u5897\u52A0\u91CF\u3092\u6709\u6599\u3067\u5909\
  \u66F4\u3057\u3066\u76EE\u6A19\u5024\u306B\u5230\u9054\u3059\u308B\u6700\u5C0F\u56DE\
  \u6570"
---

初期資金零から各日、現在の等級の賃金を得るか、費用を払って次の等級へ昇る。賃金が非減少の列で、目標額を貯める最少日数を求める。

## API

`eez::daily::linear_promotion_savings(wages,fees,target)`

最小日数、最終等級、各等級で働く日数。昇格そのものに各一日かかる。 賃金は正の非減少列、費用と目標額は非負の int。最終等級は0始まり。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LinearPromotionSavings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=linear_promotion_savings({1,3,10,11},{1,2,7},15); assert(p.days==6);
}
~~~

## 成立する理由

先の等級ほど同じ一日の収入が下がらない。ある等級を通過するなら、研修費の不足分だけをその場で稼ぎ、余分な労働は次へ送って損がない。等級ごとにここを最終地点とした必要日数を比較する。

**関連問題：** [CF1512F](https://codeforces.com/contest/1512/problem/F)
