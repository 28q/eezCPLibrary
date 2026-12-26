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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSegmentRestarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSegmentRestarts.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingSegmentRestarts.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSegmentRestarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSegmentRestarts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// The first\
    \ term of each block is positive, and the signs alternate inside it.\ninline std::int64_t\
    \ alternating_segment_restarts(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many cells\");\n  }\n  if (a.empty()) {\n    return\
    \ 0;\n  }\n  std::int64_t plus = a.front(), best = plus;\n  for (std::size_t i\
    \ = 1; i < a.size(); ++i) {\n    const auto next = best + a[i], minus = plus -\
    \ a[i];\n    plus = next;\n    best = std::max(next, minus);\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSegmentRestarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSegmentRestarts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// The first\
    \ term of each block is positive, and the signs alternate inside it.\ninline std::int64_t\
    \ alternating_segment_restarts(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many cells\");\n  }\n  if (a.empty()) {\n    return\
    \ 0;\n  }\n  std::int64_t plus = a.front(), best = plus;\n  for (std::size_t i\
    \ = 1; i < a.size(); ++i) {\n    const auto next = best + a[i], minus = plus -\
    \ a[i];\n    plus = next;\n    best = std::max(next, minus);\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingSegmentRestarts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingSegmentRestarts.hpp
layout: document
title: "\u533A\u9593\u306E\u5148\u982D\u3067\u7B26\u53F7\u3092\u30EA\u30BB\u30C3\u30C8\
  \u3057\u3066\u4EA4\u4EE3\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列を連続区間に分割し、各区間の先頭を正符号として以後交互に加減算する。全区間の得点和の最大値を求める。

## API

`eez::daily::alternating_segment_restarts(a)`

最大得点。空列は0。 任意の境界で新しい区間を始められる。元列を並べ替えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSegmentRestarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_segment_restarts({1,-2,3,4})==10);
}
~~~

## 成立する理由

各新しい点は区間を切って常に正にできる。負にできるのは直前が正の場合だけ。この二状態の最良値があれば十分で、直前までの最大得点と正で終わる最大得点を持てば更新できる。

**関連問題：** [LC3196](https://leetcode.com/problems/maximize-total-cost-of-alternating-subarrays/)
