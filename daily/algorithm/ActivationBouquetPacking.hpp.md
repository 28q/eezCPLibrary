---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationBouquetPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationBouquetPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/ActivationBouquetPacking.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationBouquetPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationBouquetPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ActivationBouquetPlan {\n  int day;\n  std::vector<int> starts;\n\
    };\ninline std::optional<ActivationBouquetPlan> activation_bouquet_packing(const\
    \ std::vector<int> &a,\n                                                     \
    \                  int bouquets, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (bouquets\
    \ < 0 || width <= 0 || std::any_of(a.begin(), a.end(), [](int x) { return x <\
    \ 0; })) {\n    throw std::invalid_argument(\"invalid bouquet condition\");\n\
    \  }\n  if (!bouquets) {\n    return ActivationBouquetPlan{0, {}};\n  }\n  if\
    \ (std::int64_t(bouquets) * width > static_cast<std::int64_t>(a.size())) {\n \
    \   return std::nullopt;\n  }\n  auto pack = [&](int day, std::vector<int> *out)\
    \ {\n    int streak = 0, got = 0;\n    for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n      streak = (a[i] <= day ? streak + 1 : 0);\n      if (streak ==\
    \ width) {\n        if (out) {\n          out->push_back(i - width + 1);\n   \
    \     }\n        streak = 0;\n        if (++got == bouquets) {\n          return\
    \ true;\n        }\n      }\n    }\n    return false;\n  };\n  int lo = 0, hi\
    \ = *std::max_element(a.begin(), a.end());\n  while (lo < hi) {\n    int m = lo\
    \ + (hi - lo) / 2;\n    if (pack(m, nullptr)) {\n      hi = m;\n    } else {\n\
    \      lo = m + 1;\n    }\n  }\n  ActivationBouquetPlan ans{lo, {}};\n  pack(lo,\
    \ &ans.starts);\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationBouquetPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationBouquetPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ActivationBouquetPlan {\n  int day;\n  std::vector<int> starts;\n\
    };\ninline std::optional<ActivationBouquetPlan> activation_bouquet_packing(const\
    \ std::vector<int> &a,\n                                                     \
    \                  int bouquets, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (bouquets\
    \ < 0 || width <= 0 || std::any_of(a.begin(), a.end(), [](int x) { return x <\
    \ 0; })) {\n    throw std::invalid_argument(\"invalid bouquet condition\");\n\
    \  }\n  if (!bouquets) {\n    return ActivationBouquetPlan{0, {}};\n  }\n  if\
    \ (std::int64_t(bouquets) * width > static_cast<std::int64_t>(a.size())) {\n \
    \   return std::nullopt;\n  }\n  auto pack = [&](int day, std::vector<int> *out)\
    \ {\n    int streak = 0, got = 0;\n    for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n      streak = (a[i] <= day ? streak + 1 : 0);\n      if (streak ==\
    \ width) {\n        if (out) {\n          out->push_back(i - width + 1);\n   \
    \     }\n        streak = 0;\n        if (++got == bouquets) {\n          return\
    \ true;\n        }\n      }\n    }\n    return false;\n  };\n  int lo = 0, hi\
    \ = *std::max_element(a.begin(), a.end());\n  while (lo < hi) {\n    int m = lo\
    \ + (hi - lo) / 2;\n    if (pack(m, nullptr)) {\n      hi = m;\n    } else {\n\
    \      lo = m + 1;\n    }\n  }\n  ActivationBouquetPlan ans{lo, {}};\n  pack(lo,\
    \ &ans.starts);\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ActivationBouquetPacking.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ActivationBouquetPacking.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u6709\u52B9\u5316\u6642\u523B\u304B\u3089\u9577\u3055\
  \ K \u306E\u975E\u4EA4\u5DEE\u533A\u9593 M \u500B\u3092\u9078\u3079\u308B\u6700\u5C0F\
  \u6642\u523B"
---

各位置が有効になる時刻が与えられる。全位置が有効な長さ K の互いに重ならない区間を M 個選べる最小時刻を求める。

## API

`eez::daily::activation_bouquet_packing(days, bouquets, width)`

最初の日と、選択した花束の開始位置。 日は非負。$M\ge 0,K\ge1$。条件外は `invalid_argument`、$M=0$ は日 0、不足なら `nullopt`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大日を $D$ として時間 $O(N\log(D+2))$、出力以外の補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ActivationBouquetPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=activation_bouquet_packing({1,10,3,10,2},3,1); assert(x && x->day==3);
}
~~~

## 成立する理由

ある日で使える花を極大連続区間に分けると、各長さ $L$ の区間では左から順に $\lfloor L/K\rfloor$ 本取れる。作れる本数は日に対し単調なので最初の可行日を二分探索する。

**関連問題：** [LC1482](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/)
