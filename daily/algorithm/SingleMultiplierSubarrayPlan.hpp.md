---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMultiplierSubarrayPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMultiplierSubarrayPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMultiplierSubarrayPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMultiplierSubarrayPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SingleMultiplierPlan {\n  std::int64_t score;\n\
    \  int l, r, mul_l, mul_r;\n};\ninline SingleMultiplierPlan single_multiplier_subarray_plan(const\
    \ std::vector<int> &a,\n                                                     \
    \       int multiplier) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const I x = multiplier;\n  I mag = std::max<I>(1, x < 0 ?\
    \ -x : x), cap = std::numeric_limits<I>::max() / mag;\n  for (I v : a) {\n   \
    \ I d = v < 0 ? -v : v;\n    if (d > cap) {\n      throw std::overflow_error(\"\
    absolute sum bound\");\n    }\n    cap -= d;\n  }\n  std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> dp;\n  SingleMultiplierPlan best{0, 0, 0, 0, 0};\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    I v = a[i];\n    std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> next;\n    auto offer = [&](int j, SingleMultiplierPlan p) {\n      if (!next[j]\
    \ || p.score > next[j]->score) {\n        next[j] = p;\n      }\n      if (p.score\
    \ > best.score) {\n        best = p;\n      }\n    };\n    offer(0, {v, i, i +\
    \ 1, i + 1, i + 1});\n    offer(1, {x * v, i, i + 1, i, i + 1});\n    for (int\
    \ j = 0; j < 3; ++j) {\n      if (dp[j]) {\n        auto p = *dp[j];\n       \
    \ ++p.r;\n        if (j <= 1) {\n          auto z = p;\n          z.score += x\
    \ * v;\n          if (j == 0) {\n            z.mul_l = i;\n          }\n     \
    \     z.mul_r = i + 1;\n          offer(1, z);\n        }\n        p.score +=\
    \ v;\n        if (!j) {\n          p.mul_l = p.mul_r = i + 1;\n        }\n   \
    \     offer(j ? 2 : 0, p);\n      }\n    }\n    dp = next;\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMultiplierSubarrayPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMultiplierSubarrayPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SingleMultiplierPlan {\n  std::int64_t score;\n\
    \  int l, r, mul_l, mul_r;\n};\ninline SingleMultiplierPlan single_multiplier_subarray_plan(const\
    \ std::vector<int> &a,\n                                                     \
    \       int multiplier) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const I x = multiplier;\n  I mag = std::max<I>(1, x < 0 ?\
    \ -x : x), cap = std::numeric_limits<I>::max() / mag;\n  for (I v : a) {\n   \
    \ I d = v < 0 ? -v : v;\n    if (d > cap) {\n      throw std::overflow_error(\"\
    absolute sum bound\");\n    }\n    cap -= d;\n  }\n  std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> dp;\n  SingleMultiplierPlan best{0, 0, 0, 0, 0};\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    I v = a[i];\n    std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> next;\n    auto offer = [&](int j, SingleMultiplierPlan p) {\n      if (!next[j]\
    \ || p.score > next[j]->score) {\n        next[j] = p;\n      }\n      if (p.score\
    \ > best.score) {\n        best = p;\n      }\n    };\n    offer(0, {v, i, i +\
    \ 1, i + 1, i + 1});\n    offer(1, {x * v, i, i + 1, i, i + 1});\n    for (int\
    \ j = 0; j < 3; ++j) {\n      if (dp[j]) {\n        auto p = *dp[j];\n       \
    \ ++p.r;\n        if (j <= 1) {\n          auto z = p;\n          z.score += x\
    \ * v;\n          if (j == 0) {\n            z.mul_l = i;\n          }\n     \
    \     z.mul_r = i + 1;\n          offer(1, z);\n        }\n        p.score +=\
    \ v;\n        if (!j) {\n          p.mul_l = p.mul_r = i + 1;\n        }\n   \
    \     offer(j ? 2 : 0, p);\n      }\n    }\n    dp = next;\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleMultiplierSubarrayPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleMultiplierSubarrayPlan.hpp
layout: document
title: "\u4E00\u533A\u9593\u3060\u3051\u5B9A\u6570\u4E57\u7B97\u3057\u305F\u5F8C\u306E\
  \u6700\u5927\u90E8\u5206\u5217\u548C\u3092\u5FA9\u5143\u3059\u308B"
---

符号付き列の高々一つの連続区間に整数 $X$ を掛ける。操作後の連続部分列和を最大化し、採用した部分列と乗算範囲を求める。

## API

`eez::daily::single_multiplier_subarray_plan(a,x)`

最大和、採用区間とその中の乗算区間（半開）。空区間も可。 安全のため $\max(1,\lvert X\rvert)\sum\lvert A_i\rvert$ が INT64_MAX 以下の入力を扱う。超えれば overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMultiplierSubarrayPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=single_multiplier_subarray_plan({2,-5,1},-2); assert(q.score==13 && q.mul_l==1 && q.mul_r==2);
}
~~~

## 成立する理由

選ぶ部分列の外にある乗算は得点に影響しない。固定した右端で乗算前・乗算中・乗算後の三状態を作り、一つ左から延ばすかここで開始する。各状態の最適候補に始点と乗算境界を持たせれば復元も定数空間。

**関連問題：** [CF1155D](https://codeforces.com/contest/1155/problem/D)
