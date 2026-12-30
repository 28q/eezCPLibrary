---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedWinterModeChanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedWinterModeChanges.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedWinterModeChanges.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedWinterModeChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedWinterModeChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WinterModePlan {\n  int changes;\n  std::vector<bool> winter;\n};\n\
    inline std::optional<WinterModePlan> limited_winter_mode_changes(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative duration cap\");\n  }\n  int\
    \ n = (int)a.size(), last = -1, need = 0;\n  std::vector<bool> winter(n, false);\n\
    \  std::vector<std::pair<int, int>> gaps;\n  for (int i = 0; i < n; ++i) {\n \
    \   if (a[i] < 0) {\n      ++need;\n      winter[i] = true;\n      if (last >=\
    \ 0 && last + 1 < i) {\n        gaps.emplace_back(i - last - 1, last + 1);\n \
    \     }\n      last = i;\n    }\n  }\n  if (need > k) {\n    return std::nullopt;\n\
    \  }\n  if (!need) {\n    return WinterModePlan{0, winter};\n  }\n  int left =\
    \ k - need;\n  std::sort(gaps.begin(), gaps.end());\n  for (auto [len, start]\
    \ : gaps) {\n    if (len > left) {\n      break;\n    }\n    left -= len;\n  \
    \  std::fill(winter.begin() + start, winter.begin() + start + len, true);\n  }\n\
    \  if (n - last - 1 <= left) {\n    std::fill(winter.begin() + last + 1, winter.end(),\
    \ true);\n  }\n  bool old = false;\n  int cost = 0;\n  for (bool v : winter) {\n\
    \    cost += v != old;\n    old = v;\n  }\n  return WinterModePlan{cost, winter};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedWinterModeChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedWinterModeChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WinterModePlan {\n  int changes;\n  std::vector<bool> winter;\n};\n\
    inline std::optional<WinterModePlan> limited_winter_mode_changes(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative duration cap\");\n  }\n  int\
    \ n = (int)a.size(), last = -1, need = 0;\n  std::vector<bool> winter(n, false);\n\
    \  std::vector<std::pair<int, int>> gaps;\n  for (int i = 0; i < n; ++i) {\n \
    \   if (a[i] < 0) {\n      ++need;\n      winter[i] = true;\n      if (last >=\
    \ 0 && last + 1 < i) {\n        gaps.emplace_back(i - last - 1, last + 1);\n \
    \     }\n      last = i;\n    }\n  }\n  if (need > k) {\n    return std::nullopt;\n\
    \  }\n  if (!need) {\n    return WinterModePlan{0, winter};\n  }\n  int left =\
    \ k - need;\n  std::sort(gaps.begin(), gaps.end());\n  for (auto [len, start]\
    \ : gaps) {\n    if (len > left) {\n      break;\n    }\n    left -= len;\n  \
    \  std::fill(winter.begin() + start, winter.begin() + start + len, true);\n  }\n\
    \  if (n - last - 1 <= left) {\n    std::fill(winter.begin() + last + 1, winter.end(),\
    \ true);\n  }\n  bool old = false;\n  int cost = 0;\n  for (bool v : winter) {\n\
    \    cost += v != old;\n    old = v;\n  }\n  return WinterModePlan{cost, winter};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LimitedWinterModeChanges.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedWinterModeChanges.hpp
layout: document
title: "\u6307\u5B9A\u5FC5\u9808\u4F4D\u7F6E\u3092\u542B\u3080\u4E8C\u5024\u5217\u3067\
  1\u306E\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u6700\u5C0F\u5909\u5316\u6570"
---

長さ N の二値列の一部の位置では1が必須である。1の総数を K 以下にして、初期状態0から隣接時刻で値を切り替える回数を最小化する。

## API

`eez::daily::limited_winter_mode_changes(temperature,k)`

最少回数と、各日の冬装備の有無。不能なら nullopt。 最後に夏装備へ戻す必要はない。気温零は夏装備可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LimitedWinterModeChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=limited_winter_mode_changes({-1,2,-3,5},3); assert(p && p->changes==2);
}
~~~

## 成立する理由

寒冷日間の空白を全て冬装備で埋めると交換を二回省ける。同じ削減なら短い空白から使うのが最善。最後の空白だけは一回分の削減なので、内部をできるだけ埋めた残量で検討する。

**関連問題：** [CF747D](https://codeforces.com/contest/747/problem/D)
