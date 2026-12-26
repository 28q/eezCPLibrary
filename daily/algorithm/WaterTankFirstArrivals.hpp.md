---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WaterTankFirstArrivals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WaterTankFirstArrivals.hpp
  bundledCode: "#line 2 \"daily/algorithm/WaterTankFirstArrivals.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WaterTankFirstArrivals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WaterTankFirstArrivals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> water_tank_first_arrivals(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<int,\
    \ int>> st;\n  std::int64_t total = 0;\n  std::vector<std::int64_t> ans;\n  for\
    \ (int h : a) {\n    if (h < 0) {\n      throw std::invalid_argument(\"negative\
    \ wall\");\n    }\n    int count = 1;\n    while (!st.empty() && st.back().first\
    \ <= h) {\n      auto [x, m] = st.back();\n      st.pop_back();\n      count +=\
    \ m;\n      total -= std::int64_t(x) * m;\n    }\n    st.emplace_back(h, count);\n\
    \    total += std::int64_t(h) * count;\n    ans.push_back(total + 1);\n  }\n \
    \ return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WaterTankFirstArrivals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WaterTankFirstArrivals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> water_tank_first_arrivals(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<int,\
    \ int>> st;\n  std::int64_t total = 0;\n  std::vector<std::int64_t> ans;\n  for\
    \ (int h : a) {\n    if (h < 0) {\n      throw std::invalid_argument(\"negative\
    \ wall\");\n    }\n    int count = 1;\n    while (!st.empty() && st.back().first\
    \ <= h) {\n      auto [x, m] = st.back();\n      st.pop_back();\n      count +=\
    \ m;\n      total -= std::int64_t(x) * m;\n    }\n    st.emplace_back(h, count);\n\
    \    total += std::int64_t(h) * count;\n    ans.push_back(total + 1);\n  }\n \
    \ return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WaterTankFirstArrivals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WaterTankFirstArrivals.hpp
layout: document
title: "\u5DE6\u7AEF\u304B\u3089\u6CE8\u6C34\u3057\u305F\u3068\u304D\u5404\u4ED5\u5207\
  \u308A\u3092\u521D\u3081\u3066\u8D8A\u3048\u308B\u6642\u523B"
---

空の水槽を高さ $H_i$ の板で区切り、左端へ毎回一単位注ぐ。左から順に、左水位が右水位と板高の両方を超えたら一単位を右へ送る。各区画に初めて水が届く回を求める。

## API

`eez::daily::water_tank_first_arrivals(h)`

各板を越える最初の回数。 板高は非負整数。空なら空列。出力は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/WaterTankFirstArrivals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=water_tank_first_arrivals({3,1,4,1,5}); assert((v==std::vector<std::int64_t>{4,5,13,14,26}));
}
~~~

## 成立する理由

板 $i$ を越す直前に左側の各区画 $j$ に残る量は、そこから $i$ までの板高の最大値になる。これらが満ちるまで右へ到達せず、次の一滴が初到達する。末尾最大値の等しい区画数を単調スタックでまとめ、一枚を一度だけ積み下ろしする。

**関連問題：** [ABC359E](https://atcoder.jp/contests/abc359/tasks/abc359_e)
