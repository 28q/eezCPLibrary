---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroAndSegmentPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroAndSegmentPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/ZeroAndSegmentPacking.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroAndSegmentPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroAndSegmentPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ZeroAndPacking\
    \ {\n  std::uint32_t minimum;\n  std::vector<int> ends;\n};\ninline ZeroAndPacking\
    \ zero_and_segment_packing(const std::vector<std::uint32_t> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty()) {\n    return\
    \ {0, {}};\n  }\n  const int n = static_cast<int>(a.size());\n  std::uint32_t\
    \ global = ~std::uint32_t(0);\n  for (auto v : a) {\n    global &= v;\n  }\n \
    \ if (global) {\n    return {global, {n}};\n  }\n  std::uint32_t cur = ~std::uint32_t(0);\n\
    \  std::vector<int> ends;\n  for (int i = 0; i < n; ++i) {\n    cur &= a[i];\n\
    \    if (!cur) {\n      ends.push_back(i + 1);\n      cur = ~std::uint32_t(0);\n\
    \    }\n  }\n  ends.back() = n;\n  return {0, ends};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroAndSegmentPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroAndSegmentPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ZeroAndPacking\
    \ {\n  std::uint32_t minimum;\n  std::vector<int> ends;\n};\ninline ZeroAndPacking\
    \ zero_and_segment_packing(const std::vector<std::uint32_t> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty()) {\n    return\
    \ {0, {}};\n  }\n  const int n = static_cast<int>(a.size());\n  std::uint32_t\
    \ global = ~std::uint32_t(0);\n  for (auto v : a) {\n    global &= v;\n  }\n \
    \ if (global) {\n    return {global, {n}};\n  }\n  std::uint32_t cur = ~std::uint32_t(0);\n\
    \  std::vector<int> ends;\n  for (int i = 0; i < n; ++i) {\n    cur &= a[i];\n\
    \    if (!cur) {\n      ends.push_back(i + 1);\n      cur = ~std::uint32_t(0);\n\
    \    }\n  }\n  ends.back() = n;\n  return {0, ends};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ZeroAndSegmentPacking.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroAndSegmentPacking.hpp
layout: document
title: "\u5404\u30D6\u30ED\u30C3\u30AF\u306E AND \u306E\u7DCF\u548C\u3092\u6700\u5C0F\
  \u306B\u3057\u305F\u4E0A\u3067\u500B\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
---

非負整数列を連続ブロックに分ける。各ブロックのビット AND の総和を最小化し、その最小値を保てる最多ブロック数の分割を一つ求める。

## API

`eez::daily::zero_and_segment_packing(a)`

AND 総和の最小値と分割の右端。 値は `uint32_t`。空列は総和 0・空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroAndSegmentPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=zero_and_segment_packing({1,0,2,0,1}); assert(p.minimum==0 && p.ends.size()==2);
}
~~~

## 成立する理由

全列の AND は、どの区間の AND にも含まれるビットなので一個への分割が最小総和を達成する。それが正なら二ブロック以上では必ず悪化する。0 なら各 AND を 0 にする必要があり、条件を初めて満たした位置で切る貪欲が後続部分を最も長く残す。余った末尾は最後の区間に吸収できる。

**関連問題：** [LC2871](https://leetcode.com/problems/split-array-into-maximum-number-of-subarrays/)
