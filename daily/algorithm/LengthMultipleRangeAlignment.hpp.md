---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_15.cpp
    title: tests/sequence_transforms/range2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LengthMultipleRangeAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthMultipleRangeAlignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/LengthMultipleRangeAlignment.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthMultipleRangeAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthMultipleRangeAlignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LengthMultipleStep {\n  int left, right;\n  std::vector<std::int64_t>\
    \ delta;\n};\ninline std::vector<LengthMultipleStep> length_multiple_range_alignment(const\
    \ std::vector<int> &a,\n                                                     \
    \                  const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"unequal lengths\");\n  }\n\
    \  using L = std::int64_t;\n  int n = (int)a.size();\n  std::vector<L> diff(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    diff[i] = L(a[i]) - b[i];\n  }\n  std::vector<LengthMultipleStep>\
    \ out;\n  auto fix = [&](int l, std::vector<L> d) {\n    if (std::any_of(d.begin(),\
    \ d.end(), [](L x) { return x != 0; })) {\n      for (int j = 0; j < (int)d.size();\
    \ ++j) {\n        diff[l + j] += d[j];\n      }\n      out.push_back({l, l + (int)d.size(),\
    \ std::move(d)});\n    }\n  };\n  if (!n) {\n    return out;\n  }\n  if (n > 1)\
    \ {\n    std::vector<L> d(n - 1);\n    for (int i = 0; i < n - 1; ++i) {\n   \
    \   d[i] = (diff[i] % n) * (n - 1);\n    }\n    fix(0, std::move(d));\n  }\n \
    \ fix(n - 1, {-diff[n - 1]});\n  std::vector<L> d(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    d[i] = -diff[i];\n  }\n  fix(0, std::move(d));\n  return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthMultipleRangeAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthMultipleRangeAlignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LengthMultipleStep {\n  int left, right;\n  std::vector<std::int64_t>\
    \ delta;\n};\ninline std::vector<LengthMultipleStep> length_multiple_range_alignment(const\
    \ std::vector<int> &a,\n                                                     \
    \                  const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"unequal lengths\");\n  }\n\
    \  using L = std::int64_t;\n  int n = (int)a.size();\n  std::vector<L> diff(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    diff[i] = L(a[i]) - b[i];\n  }\n  std::vector<LengthMultipleStep>\
    \ out;\n  auto fix = [&](int l, std::vector<L> d) {\n    if (std::any_of(d.begin(),\
    \ d.end(), [](L x) { return x != 0; })) {\n      for (int j = 0; j < (int)d.size();\
    \ ++j) {\n        diff[l + j] += d[j];\n      }\n      out.push_back({l, l + (int)d.size(),\
    \ std::move(d)});\n    }\n  };\n  if (!n) {\n    return out;\n  }\n  if (n > 1)\
    \ {\n    std::vector<L> d(n - 1);\n    for (int i = 0; i < n - 1; ++i) {\n   \
    \   d[i] = (diff[i] % n) * (n - 1);\n    }\n    fix(0, std::move(d));\n  }\n \
    \ fix(n - 1, {-diff[n - 1]});\n  std::vector<L> d(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    d[i] = -diff[i];\n  }\n  fix(0, std::move(d));\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LengthMultipleRangeAlignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LengthMultipleRangeAlignment.hpp
layout: document
title: "\u533A\u9593\u9577\u306E\u500D\u6570\u3092\u5404\u70B9\u3078\u8DB3\u3057\u3066\
  \u4E09\u624B\u4EE5\u5185\u3067\u76EE\u6A19\u5217\u306B\u3059\u308B"
---

区間を選び、その長さの任意の整数倍を各位置に独立に加える。整数列 $P$ を同長の $Q$ にする三手以内の手順を求める。

## API

`eez::daily::length_multiple_range_alignment(from,to)`

各手の半開区間と位置ごとの加算量。最短性は保証しない。 両列は同長。加算量は int64_t。零効果の手は省く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（出力を含む）。

## 使用例

~~~cpp
#include "daily/algorithm/LengthMultipleRangeAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=length_multiple_range_alignment({1,4,2},{7,-1,3}); assert(!p.empty() && p.size()<=3);
}
~~~

## 成立する理由

長さ $N-1$ の接頭辞では、現在値と目標との差の剰余に応じて $N-1$ の倍数を足し、差を $N$ の倍数にする。末尾一点を合わせてから、全区間の一手で残りを消す。長さ零・一は別扱い。

**関連問題：** [CF1396A](https://codeforces.com/contest/1396/problem/A)
