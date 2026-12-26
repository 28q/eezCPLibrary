---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FruitPurchaseCoveragePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FruitPurchaseCoveragePlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FruitPurchaseCoveragePlan.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FruitPurchaseCoveragePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FruitPurchaseCoveragePlan.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct FruitCoveragePurchases {\n  std::int64_t cost = 0;\n  std::vector<int>\
    \ paid;\n};\ninline FruitCoveragePurchases fruit_purchase_coverage_plan(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<std::int64_t> cost(n + 1);\n  std::vector<int>\
    \ next(n);\n  std::deque<int> q;\n  for (int i = n - 1; i >= 0; --i) {\n    if\
    \ (a[i] < 0) {\n      throw std::invalid_argument(\"negative price\");\n    }\n\
    \    int last = std::min(n, 2 * i + 2);\n    while (!q.empty() && q.front() >\
    \ last) {\n      q.pop_front();\n    }\n    while (!q.empty() && cost[q.back()]\
    \ >= cost[i + 1]) {\n      q.pop_back();\n    }\n    q.push_back(i + 1);\n   \
    \ next[i] = q.front();\n    cost[i] = a[i] + cost[next[i]];\n  }\n  FruitCoveragePurchases\
    \ out;\n  out.cost = cost[0];\n  for (int i = 0; i < n; i = next[i]) {\n    out.paid.push_back(i);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FruitPurchaseCoveragePlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FruitPurchaseCoveragePlan.hpp
layout: document
title: "\u54C1\u756A\u3068\u540C\u6570\u306E\u5F8C\u7D9A\u5546\u54C1\u304C\u7121\u6599\
  \u306B\u306A\u308B\u8CFC\u5165\u8A08\u753B\u3092\u5FA9\u5143\u3059\u308B"
---

一始まりの品番 $i$ の商品を買うと、次に並ぶ $i$ 品まで無料にできる。無料対象もあえて購入できる。全品取得に必要な最小支払いと購入位置を求める。

## API

`eez::daily::fruit_purchase_coverage_plan(prices)`

最小費用と、実際に代金を支払う0始まり添字。 価格は非負。割引の併用で費用が負になることはない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FruitPurchaseCoveragePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fruit_purchase_coverage_plan({26,18,6,12,49,7,45,45}); assert(p.cost==39);
}
~~~

## 成立する理由

$i$ 番を買った後の次の購入先は $i+1$ 番から $2i+1$ 番まで。追加購入が要らなくなる終端を費用零とし、後ろから範囲最小値を更新する。窓が左にだけ動くので単調両端キューで最安の添字を保持できる。

**関連問題：** [LC2944](https://leetcode.com/problems/minimum-number-of-coins-for-fruits/)
