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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCarpetCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCarpetCoverage.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedCarpetCoverage.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCarpetCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCarpetCoverage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t minimum_uncovered_carpet_weight(const std::vector<int>\
    \ &weight,\n                                                    int carpet_count,\
    \ int max_length) {\n  if (carpet_count < 0 || max_length < 1 ||\n      std::any_of(weight.begin(),\
    \ weight.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    invalid carpet input\");\n  }\n  if (weight.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(weight.size());\n  if (carpet_count >= n / max_length +\
    \ (n % max_length != 0)) {\n    return 0;\n  }\n  std::vector<std::int64_t> old(n\
    \ + 1), next(n + 1);\n  old[0] = 0;\n  for (int i = 0; i < n; ++i) {\n    old[i\
    \ + 1] = old[i] + weight[i];\n  }\n  for (int j = 0; j < carpet_count; ++j) {\n\
    \    next[0] = 0;\n    for (int i = 1; i <= n; ++i) {\n      next[i] = std::min(next[i\
    \ - 1] + weight[i - 1], old[std::max(0, i - max_length)]);\n    }\n    next.swap(old);\n\
    \  }\n  return old[n];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCarpetCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCarpetCoverage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t minimum_uncovered_carpet_weight(const std::vector<int>\
    \ &weight,\n                                                    int carpet_count,\
    \ int max_length) {\n  if (carpet_count < 0 || max_length < 1 ||\n      std::any_of(weight.begin(),\
    \ weight.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    invalid carpet input\");\n  }\n  if (weight.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(weight.size());\n  if (carpet_count >= n / max_length +\
    \ (n % max_length != 0)) {\n    return 0;\n  }\n  std::vector<std::int64_t> old(n\
    \ + 1), next(n + 1);\n  old[0] = 0;\n  for (int i = 0; i < n; ++i) {\n    old[i\
    \ + 1] = old[i] + weight[i];\n  }\n  for (int j = 0; j < carpet_count; ++j) {\n\
    \    next[0] = 0;\n    for (int i = 1; i <= n; ++i) {\n      next[i] = std::min(next[i\
    \ - 1] + weight[i - 1], old[std::max(0, i - max_length)]);\n    }\n    next.swap(old);\n\
    \  }\n  return old[n];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedCarpetCoverage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedCarpetCoverage.hpp
layout: document
title: "\u9577\u3055 L \u4EE5\u4E0B\u306E\u533A\u9593\u3092\u9AD8\u3005 C \u500B\u9078\
  \u3076\u672A\u88AB\u8986\u91CD\u307F\u548C\u306E\u6700\u5C0F\u5316"
---

非負重み列に対し、長さ L 以下の区間を高々 C 個選び、どの区間にも含まれない位置の重み和を最小化する。

## API

`eez::daily::minimum_uncovered_carpet_weight(weight,c,l)`

最小の未被覆重み。 重なって置いてよい。$C\ge0,L\ge1$、重み非負。条件違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $C>0$ なら $O(NC)$ 時間・$O(N)$ 空間。$C=0$ は $O(N)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedCarpetCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(minimum_uncovered_carpet_weight({3,0,4,1,2},1,3)==3);
}
~~~

## 成立する理由

最後の点を覆わないならその重みを足す。覆うなら、最後を覆う一枚は左に最大限伸ばしてよい。残る接頭辞を一枚少ない敷物で最適化すればよいので、各枚数で左から右へ計算する。

**関連問題：** [LC2209](https://leetcode.com/problems/minimum-white-tiles-after-covering-with-carpets/)
