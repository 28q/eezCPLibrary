---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveSpellDemands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveSpellDemands.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConsecutiveSpellDemands.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveSpellDemands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveSpellDemands.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RampSpellPlan {\n  std::int64_t mana;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> runs;\n};\n// At integer time t, strength is 0 when idle, or\
    \ 1 when restarting, or previous strength + 1 when\n// continuing. Charge mana\
    \ equal to strength on each active tick. Demands impose LOWER bounds.\ninline\
    \ RampSpellPlan consecutive_spell_demands(const std::vector<std::pair<int, int>>\
    \ &demands) {\n  if (demands.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many demands\");\n  }\n  using I\
    \ = std::int64_t;\n  std::vector<std::pair<I, I>> ranges;\n  for (auto [t, p]\
    \ : demands) {\n    if (p < 0) {\n      throw std::invalid_argument(\"negative\
    \ demand\");\n    }\n    if (p) {\n      ranges.emplace_back(I(t) - p + 1, I(t)\
    \ + 1);\n    }\n  }\n  std::sort(ranges.begin(), ranges.end());\n  RampSpellPlan\
    \ out{0, {}};\n  for (auto [l, r] : ranges) {\n    if (out.runs.empty() || out.runs.back().second\
    \ <= l) {\n      out.runs.emplace_back(l, r);\n    } else {\n      out.runs.back().second\
    \ = std::max(out.runs.back().second, r);\n    }\n  }\n  for (auto [l, r] : out.runs)\
    \ {\n    const I len = r - l;\n    const I a = len % 2 == 0 ? len / 2 : len, b\
    \ = len % 2 == 0 ? len + 1 : (len + 1) / 2;\n    if (a > (std::numeric_limits<I>::max()\
    \ - out.mana) / b) {\n      throw std::overflow_error(\"total mana exceeds int64\"\
    );\n    }\n    out.mana += a * b;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveSpellDemands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveSpellDemands.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RampSpellPlan {\n  std::int64_t mana;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> runs;\n};\n// At integer time t, strength is 0 when idle, or\
    \ 1 when restarting, or previous strength + 1 when\n// continuing. Charge mana\
    \ equal to strength on each active tick. Demands impose LOWER bounds.\ninline\
    \ RampSpellPlan consecutive_spell_demands(const std::vector<std::pair<int, int>>\
    \ &demands) {\n  if (demands.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many demands\");\n  }\n  using I\
    \ = std::int64_t;\n  std::vector<std::pair<I, I>> ranges;\n  for (auto [t, p]\
    \ : demands) {\n    if (p < 0) {\n      throw std::invalid_argument(\"negative\
    \ demand\");\n    }\n    if (p) {\n      ranges.emplace_back(I(t) - p + 1, I(t)\
    \ + 1);\n    }\n  }\n  std::sort(ranges.begin(), ranges.end());\n  RampSpellPlan\
    \ out{0, {}};\n  for (auto [l, r] : ranges) {\n    if (out.runs.empty() || out.runs.back().second\
    \ <= l) {\n      out.runs.emplace_back(l, r);\n    } else {\n      out.runs.back().second\
    \ = std::max(out.runs.back().second, r);\n    }\n  }\n  for (auto [l, r] : out.runs)\
    \ {\n    const I len = r - l;\n    const I a = len % 2 == 0 ? len / 2 : len, b\
    \ = len % 2 == 0 ? len + 1 : (len + 1) / 2;\n    if (a > (std::numeric_limits<I>::max()\
    \ - out.mana) / b) {\n      throw std::overflow_error(\"total mana exceeds int64\"\
    );\n    }\n    out.mana += a * b;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveSpellDemands.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveSpellDemands.hpp
layout: document
title: "\u6642\u523B\u3054\u3068\u306E\u5A01\u529B\u6761\u4EF6\u3092\u6E80\u305F\u3059\
  \u9023\u7D9A\u8A60\u5531\u306E\u6700\u5C0F\u9B54\u529B\u3092\u6C42\u3081\u308B"
---

整数時刻ごとに待機・威力1で再始動・直前より威力を1増やして継続のいずれかを選ぶ。指定時刻の最低威力を満たす魔力合計を最小化する。

## API

`eez::daily::consecutive_spell_demands(demands)`

最小魔力 `mana` とリスタートで区切った詠唱の半開区間 `runs`。 各入力は `{時刻,必要威力}`。負時刻も可、時刻下限なし。威力非負、同時刻可。最小値が64ビットに入らなければ `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveSpellDemands.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=consecutive_spell_demands({ {3,2},{6,3} });
    assert(x.mana==9 && x.runs.size()==2);
}
~~~

## 成立する理由

時刻 $t$ に威力 $p>0$ を得るには $[t-p+1,t]$ の途中で詠唱を切れない。要求区間が一点でも重なると一続きにする必要があり、接するだけの半開区間は別の詠唱に分けられる。各必須区間の長さを $s$ として魔力 $s(s+1)/2$ が必要十分。

**関連問題：** [CF1626C](https://codeforces.com/problemset/problem/1626/C)
