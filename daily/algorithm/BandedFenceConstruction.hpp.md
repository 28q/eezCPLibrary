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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BandedFenceConstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedFenceConstruction.hpp
  bundledCode: "#line 2 \"daily/algorithm/BandedFenceConstruction.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedFenceConstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BandedFenceConstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> banded_fence_construction(const std::vector<int>\
    \ &a,\n                                                                 const\
    \ std::vector<int> &hi,\n                                                    \
    \             const std::vector<int> &step) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != hi.size() || step.size() != (a.empty() ? 0 : a.size() - 1)) {\n    throw\
    \ std::invalid_argument(\"band count\");\n  }\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (a[i] > hi[i]) {\n      throw std::invalid_argument(\"reversed\
    \ range\");\n    }\n  }\n  for (int v : step) {\n    if (v < 0) {\n      throw\
    \ std::invalid_argument(\"negative slope\");\n    }\n  }\n  if (a.empty()) {\n\
    \    return std::vector<int>{};\n  }\n  std::vector<int> l = a, r = hi;\n  for\
    \ (std::size_t i = 1; i < a.size(); ++i) {\n    l[i] = static_cast<int>(std::max<std::int64_t>(l[i],\
    \ std::int64_t(l[i - 1]) - step[i - 1]));\n    r[i] = static_cast<int>(std::min<std::int64_t>(r[i],\
    \ std::int64_t(r[i - 1]) + step[i - 1]));\n    if (l[i] > r[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  std::vector<int> out(a.size());\n  out.back() =\
    \ l.back();\n  for (std::size_t i = a.size() - 1; i > 0; --i) {\n    out[i - 1]\
    \ = std::clamp(out[i], l[i - 1], r[i - 1]);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedFenceConstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BandedFenceConstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> banded_fence_construction(const std::vector<int>\
    \ &a,\n                                                                 const\
    \ std::vector<int> &hi,\n                                                    \
    \             const std::vector<int> &step) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != hi.size() || step.size() != (a.empty() ? 0 : a.size() - 1)) {\n    throw\
    \ std::invalid_argument(\"band count\");\n  }\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (a[i] > hi[i]) {\n      throw std::invalid_argument(\"reversed\
    \ range\");\n    }\n  }\n  for (int v : step) {\n    if (v < 0) {\n      throw\
    \ std::invalid_argument(\"negative slope\");\n    }\n  }\n  if (a.empty()) {\n\
    \    return std::vector<int>{};\n  }\n  std::vector<int> l = a, r = hi;\n  for\
    \ (std::size_t i = 1; i < a.size(); ++i) {\n    l[i] = static_cast<int>(std::max<std::int64_t>(l[i],\
    \ std::int64_t(l[i - 1]) - step[i - 1]));\n    r[i] = static_cast<int>(std::min<std::int64_t>(r[i],\
    \ std::int64_t(r[i - 1]) + step[i - 1]));\n    if (l[i] > r[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  std::vector<int> out(a.size());\n  out.back() =\
    \ l.back();\n  for (std::size_t i = a.size() - 1; i > 0; --i) {\n    out[i - 1]\
    \ = std::clamp(out[i], l[i - 1], r[i - 1]);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BandedFenceConstruction.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BandedFenceConstruction.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u533A\u9593\u5236\u7D04\u3068\u96A3\u63A5\u7D76\u5BFE\
  \u5DEE\u4E0A\u9650\u3092\u6E80\u305F\u3059\u5217\u306E\u69CB\u6210"
---

各位置の高さを整数区間から選ぶ。隣接する高さの差の絶対値が辺ごとの上限を超えない列を一つ求める。

## API

`eez::daily::banded_fence_construction(lo, hi, step)`

条件を満たす高さ列、または構成不能。 空列は空の解。長さの不一致、逆順の区間または負の段差は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域ともに $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BandedFenceConstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=banded_fence_construction({1,2,5},{1,6,5},{2,2}); assert(x && (*x)[1]==3);
}
~~~

## 成立する理由

位置 $i$ の可能値全体が閉区間なら、次の可能値はそれを両側に辺の上限まで伸ばし、次点の区間と交差したもの。整数の穴は生じない。最後から逆に直前の可能区間へ丸めれば全辺を満たす。

**関連問題：** [CF1469C](https://codeforces.com/problemset/problem/1469/C)
