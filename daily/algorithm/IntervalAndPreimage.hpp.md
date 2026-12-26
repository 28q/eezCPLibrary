---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_10.cpp
    title: tests/sequence_transforms/range2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalAndPreimage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalAndPreimage.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalAndPreimage.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalAndPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalAndPreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AndObservation {\n  int left, right;\n  std::uint32_t value;\n};\n\
    inline std::optional<std::vector<std::uint32_t>>\ninterval_and_preimage(int n,\
    \ const std::vector<AndObservation> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too many\
    \ positions\");\n  }\n  for (auto [l, r, v] : a) {\n    (void)v;\n    if (l <\
    \ 0 || l >= r || r > n) {\n      throw std::invalid_argument(\"invalid interval\"\
    );\n    }\n  }\n  std::vector<std::uint32_t> ans(n);\n  std::vector<int> diff(n\
    \ + 1), zeros(n + 1);\n  for (int bit = 0; bit < 32; ++bit) {\n    auto mask =\
    \ std::uint32_t(1) << bit;\n    std::fill(diff.begin(), diff.end(), 0);\n    for\
    \ (auto [l, r, v] : a) {\n      if (v & mask) {\n        ++diff[l];\n        --diff[r];\n\
    \      }\n    }\n    int active = 0;\n    zeros[0] = 0;\n    for (int i = 0; i\
    \ < n; ++i) {\n      active += diff[i];\n      if (active) {\n        ans[i] |=\
    \ mask;\n      }\n      zeros[i + 1] = zeros[i] + !active;\n    }\n    for (auto\
    \ [l, r, v] : a) {\n      if (!(v & mask) && zeros[l] == zeros[r]) {\n       \
    \ return std::nullopt;\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalAndPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalAndPreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AndObservation {\n  int left, right;\n  std::uint32_t value;\n};\n\
    inline std::optional<std::vector<std::uint32_t>>\ninterval_and_preimage(int n,\
    \ const std::vector<AndObservation> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too many\
    \ positions\");\n  }\n  for (auto [l, r, v] : a) {\n    (void)v;\n    if (l <\
    \ 0 || l >= r || r > n) {\n      throw std::invalid_argument(\"invalid interval\"\
    );\n    }\n  }\n  std::vector<std::uint32_t> ans(n);\n  std::vector<int> diff(n\
    \ + 1), zeros(n + 1);\n  for (int bit = 0; bit < 32; ++bit) {\n    auto mask =\
    \ std::uint32_t(1) << bit;\n    std::fill(diff.begin(), diff.end(), 0);\n    for\
    \ (auto [l, r, v] : a) {\n      if (v & mask) {\n        ++diff[l];\n        --diff[r];\n\
    \      }\n    }\n    int active = 0;\n    zeros[0] = 0;\n    for (int i = 0; i\
    \ < n; ++i) {\n      active += diff[i];\n      if (active) {\n        ans[i] |=\
    \ mask;\n      }\n      zeros[i + 1] = zeros[i] + !active;\n    }\n    for (auto\
    \ [l, r, v] : a) {\n      if (!(v & mask) && zeros[l] == zeros[r]) {\n       \
    \ return std::nullopt;\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalAndPreimage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalAndPreimage.hpp
layout: document
title: "\u5404\u533A\u9593\u306EAND\u306E\u6307\u5B9A\u304B\u3089\u975E\u8CA0\u6574\
  \u6570\u5217\u3092\u69CB\u6210\u3059\u308B"
---

区間ごとのビット AND が指定される。全ての等式を同時に満たす非負の 32-bit 整数列があるか判定し、あるなら各点で不要なビットを立てない解を構成する。

## API

`eez::daily::interval_and_preimage(n, observations)`

ビット包含に関して全解で最小の列、または `nullopt`。 各 `AndObservation{left,right,value}` は 0 始まり・非空半開区間。不正指定は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** ビット幅 32 を固定し、時間・領域 $O(N+M)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalAndPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=interval_and_preimage(3,{ {0,2,1},{1,3,2} }); assert(p && *p==std::vector<std::uint32_t>({1,3,2}));
}
~~~

## 成立する理由

ある区間で指定値のビットが 1 なら、区間全点でそのビットを立てる必要がある。その和集合だけを立てた列が最小候補。指定ビット 0 の区間に消えている点が一つでもあるかを接頭個数で確かめれば、不必要なビットを追加しても救えない矛盾を検出できる。

**関連問題：** [CF482B](https://codeforces.com/problemset/problem/482/B)
