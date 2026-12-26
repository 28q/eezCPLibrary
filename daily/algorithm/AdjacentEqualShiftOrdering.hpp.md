---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentEqualShiftOrdering.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentEqualShiftOrdering.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentEqualShiftOrdering.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentEqualShiftOrdering.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentEqualShiftOrdering.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// net_shift[i]\
    \ is added to positions i and i+1; negative is subtraction.\ninline std::optional<std::vector<std::int64_t>>\n\
    adjacent_equal_shift_ordering(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n <= 1) {\n    return std::vector<std::int64_t>{};\n\
    \  }\n  std::int64_t alt = 0;\n  for (int i = 0; i < n; ++i) {\n    alt += (i\
    \ % 2 ? -std::int64_t(a[i]) : std::int64_t(a[i]));\n  }\n  if (n % 2 == 0 && alt\
    \ > 0) {\n    return std::nullopt;\n  }\n  // Odd length: constant target alt.\
    \ Even length: 0,...,0,-alt.\n  const std::int64_t base = n % 2 ? alt : 0;\n \
    \ std::vector<std::int64_t> shifts(n - 1);\n  std::int64_t prev = 0;\n  for (int\
    \ i = 0; i + 1 < n; ++i) {\n    shifts[i] = base - a[i] - prev;\n    prev = shifts[i];\n\
    \  }\n  return shifts;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentEqualShiftOrdering.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentEqualShiftOrdering.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// net_shift[i]\
    \ is added to positions i and i+1; negative is subtraction.\ninline std::optional<std::vector<std::int64_t>>\n\
    adjacent_equal_shift_ordering(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n <= 1) {\n    return std::vector<std::int64_t>{};\n\
    \  }\n  std::int64_t alt = 0;\n  for (int i = 0; i < n; ++i) {\n    alt += (i\
    \ % 2 ? -std::int64_t(a[i]) : std::int64_t(a[i]));\n  }\n  if (n % 2 == 0 && alt\
    \ > 0) {\n    return std::nullopt;\n  }\n  // Odd length: constant target alt.\
    \ Even length: 0,...,0,-alt.\n  const std::int64_t base = n % 2 ? alt : 0;\n \
    \ std::vector<std::int64_t> shifts(n - 1);\n  std::int64_t prev = 0;\n  for (int\
    \ i = 0; i + 1 < n; ++i) {\n    shifts[i] = base - a[i] - prev;\n    prev = shifts[i];\n\
    \  }\n  return shifts;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentEqualShiftOrdering.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentEqualShiftOrdering.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u4E8C\u70B9\u306E\u540C\u91CF\u5897\u6E1B\u3067\u975E\
  \u6E1B\u5C11\u5217\u3092\u4F5C\u308B"
---

整数列の隣り合う二要素を一緒に1増やすか1減らす。有限回の操作で非減少にできるかと、その手順を求める。

## API

`eez::daily::adjacent_equal_shift_ordering(a)`

各隣接対に加える符号付きの回数。不能なら `nullopt`（最少回数ではない）。 途中で負になってよい。空列・一点列の手順は空。出力は64ビット。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentEqualShiftOrdering.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_equal_shift_ordering({4,1,2});
    assert(x && x->size()==2 && !adjacent_equal_shift_ordering({2,1}));
}
~~~

## 成立する理由

交互和 $S=a_0-a_1+\cdots$ は変わらない。偶数長の非減少列では $S\le0$ が必要で、条件を満たせば末尾だけ $-S$、他を0にする。奇数長では全点を $S$ にする。いずれも左端から必要量を隣接対に足すと、最後の点は交互和により目標と一致する。

**関連問題：** [CF1816C](https://codeforces.com/problemset/problem/1816/C)
