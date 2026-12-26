---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPurchaseRotations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPurchaseRotations.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicPurchaseRotations.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPurchaseRotations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPurchaseRotations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicPurchaseResult\
    \ {\n  std::int64_t cost;\n  int rotations;\n};\n// After t rotations, price of\
    \ type i is price[(i-t) mod n].\ninline CyclicPurchaseResult cyclic_purchase_rotations(const\
    \ std::vector<int> &price, int fee) {\n  if (fee < 0 || std::any_of(price.begin(),\
    \ price.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    prices and rotation fee must be nonnegative\");\n  }\n  if (price.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many prices\");\n  }\n  const int\
    \ n = static_cast<int>(price.size());\n  if (!n) {\n    return {0, 0};\n  }\n\
    \  std::vector<int> lowest(price);\n  CyclicPurchaseResult ans{std::numeric_limits<std::int64_t>::max(),\
    \ 0};\n  for (int t = 0; t < n; ++t) {\n    std::int64_t cost = std::int64_t(t)\
    \ * fee;\n    for (int i = 0; i < n; ++i) {\n      lowest[i] = std::min(lowest[i],\
    \ price[(n + i - t) % n]);\n      cost += lowest[i];\n    }\n    if (cost < ans.cost)\
    \ {\n      ans = {cost, t};\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPurchaseRotations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPurchaseRotations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicPurchaseResult\
    \ {\n  std::int64_t cost;\n  int rotations;\n};\n// After t rotations, price of\
    \ type i is price[(i-t) mod n].\ninline CyclicPurchaseResult cyclic_purchase_rotations(const\
    \ std::vector<int> &price, int fee) {\n  if (fee < 0 || std::any_of(price.begin(),\
    \ price.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    prices and rotation fee must be nonnegative\");\n  }\n  if (price.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many prices\");\n  }\n  const int\
    \ n = static_cast<int>(price.size());\n  if (!n) {\n    return {0, 0};\n  }\n\
    \  std::vector<int> lowest(price);\n  CyclicPurchaseResult ans{std::numeric_limits<std::int64_t>::max(),\
    \ 0};\n  for (int t = 0; t < n; ++t) {\n    std::int64_t cost = std::int64_t(t)\
    \ * fee;\n    for (int i = 0; i < n; ++i) {\n      lowest[i] = std::min(lowest[i],\
    \ price[(n + i - t) % n]);\n      cost += lowest[i];\n    }\n    if (cost < ans.cost)\
    \ {\n      ans = {cost, t};\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicPurchaseRotations.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicPurchaseRotations.hpp
layout: document
title: "\u4FA1\u683C\u306E\u4E26\u3073\u3092\u56DE\u8EE2\u3055\u305B\u306A\u304C\u3089\
  \u5168\u7A2E\u985E\u3092\u6700\u5B89\u3067\u96C6\u3081\u308B"
---

各位置の購入価格が固定され、一度の有料操作で品種だけが円環上を一斉に一つ進む。全種類を一度ずつ購入する最小費用を求める。

## API

`eez::daily::cyclic_purchase_rotations(price,fee)`

最小総額 `cost` と必要な一括回転数 `rotations`。 価格と回転料は非負整数。違反は `invalid_argument`。空列は費用・回転数とも0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicPurchaseRotations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cyclic_purchase_rotations({20,1,15},5);
    assert(x.cost==13 && x.rotations==2);
}
~~~

## 成立する理由

回転数を固定すれば、各品種はそれまで見た最安値で独立に買える。回転数を一つ増やすたび各品種の候補を一つ追加する。一周した後は新しい価格が現れず回転料は非負なので、$0$ 回から $N-1$ 回までで十分。

**関連問題：** [LC2735](https://leetcode.com/problems/collecting-chocolates/)

同じ操作を扱う [AGC004 B](https://atcoder.jp/contests/agc004/tasks/agc004_b) は別件として数えない。
