---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastVisitDiscountedRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastVisitDiscountedRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastVisitDiscountedRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastVisitDiscountedRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DiscountedVisitPlan {\n  std::int64_t\
    \ score;\n  std::vector<int> days;\n};\ninline DiscountedVisitPlan last_visit_discounted_rewards(const\
    \ std::vector<int> &a, int k, int d) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || d < 0) {\n    throw std::invalid_argument(\"negative cap or rate\");\n\
    \  }\n  using E = std::pair<int, int>;\n  using Q = std::priority_queue<E, std::vector<E>,\
    \ std::greater<E>>;\n  Q q;\n  std::int64_t sum = 0, best = 0;\n  int end = 0;\n\
    \  auto push = [&](int i) {\n    if (a[i] <= 0) {\n      return;\n    }\n    q.emplace(a[i],\
    \ i);\n    sum += a[i];\n    if ((int)q.size() > k) {\n      sum -= q.top().first;\n\
    \      q.pop();\n    }\n  };\n  for (int i = 0; i < (int)a.size(); ++i) {\n  \
    \  push(i);\n    auto s = sum - std::int64_t(d) * (i + 1);\n    if (s > best)\
    \ {\n      best = s;\n      end = i + 1;\n    }\n  }\n  q = Q();\n  sum = 0;\n\
    \  for (int i = 0; i < end; ++i) {\n    push(i);\n  }\n  std::vector<int> ix;\n\
    \  while (!q.empty()) {\n    ix.push_back(q.top().second);\n    q.pop();\n  }\n\
    \  std::sort(ix.begin(), ix.end());\n  return {best, ix};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastVisitDiscountedRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastVisitDiscountedRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DiscountedVisitPlan {\n  std::int64_t\
    \ score;\n  std::vector<int> days;\n};\ninline DiscountedVisitPlan last_visit_discounted_rewards(const\
    \ std::vector<int> &a, int k, int d) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || d < 0) {\n    throw std::invalid_argument(\"negative cap or rate\");\n\
    \  }\n  using E = std::pair<int, int>;\n  using Q = std::priority_queue<E, std::vector<E>,\
    \ std::greater<E>>;\n  Q q;\n  std::int64_t sum = 0, best = 0;\n  int end = 0;\n\
    \  auto push = [&](int i) {\n    if (a[i] <= 0) {\n      return;\n    }\n    q.emplace(a[i],\
    \ i);\n    sum += a[i];\n    if ((int)q.size() > k) {\n      sum -= q.top().first;\n\
    \      q.pop();\n    }\n  };\n  for (int i = 0; i < (int)a.size(); ++i) {\n  \
    \  push(i);\n    auto s = sum - std::int64_t(d) * (i + 1);\n    if (s > best)\
    \ {\n      best = s;\n      end = i + 1;\n    }\n  }\n  q = Q();\n  sum = 0;\n\
    \  for (int i = 0; i < end; ++i) {\n    push(i);\n  }\n  std::vector<int> ix;\n\
    \  while (!q.empty()) {\n    ix.push_back(q.top().second);\n    q.pop();\n  }\n\
    \  std::sort(ix.begin(), ix.end());\n  return {best, ix};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LastVisitDiscountedRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastVisitDiscountedRewards.hpp
layout: document
title: "\u7D4C\u904E\u65E5\u6570\u3067\u4FA1\u5024\u304C\u4E0B\u304C\u308B\u50AC\u3057\
  \u3092\u9AD8\u3005 K \u56DE\u9078\u3076"
---

日に一つの催しがあり、参加価値は基礎点から前回参加後の経過日数と係数 $D$ の積を引いた値。初日は時刻一、初期の参加時刻は零として最高得点を求める。

## API

`eez::daily::last_visit_discounted_rewards(scores,k,d)`

最大得点と参加した日の添字列（0始まり）。 上限と減点係数は非負。参加なしで零点を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(K+2))$ 時間、$O(K+1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/LastVisitDiscountedRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=last_visit_discounted_rewards({3,2,5,4,6},2,2); assert(p.score==2);
}
~~~

## 成立する理由

減点は前回日との差を取るので、合計が最後の参加日と $D$ の積になる。締切を順に伸ばし、それ以前の正の価値の上位 $K$ 個を保つ。最適な締切で選ばれた最後の催しが早ければそこで終えても劣らない。

**関連問題：** [CF1862E](https://codeforces.com/contest/1862/problem/E)
