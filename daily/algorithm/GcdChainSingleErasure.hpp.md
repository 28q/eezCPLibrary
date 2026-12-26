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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GcdChainSingleErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GcdChainSingleErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/GcdChainSingleErasure.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GcdChainSingleErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GcdChainSingleErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> gcd_chain_single_erasure(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n  }\n  int n = (int)a.size(), last = 0, first = -1;\n  for\
    \ (int i = 0; i + 1 < n; ++i) {\n    int h = std::gcd(a[i], a[i + 1]);\n    if\
    \ (last > h) {\n      first = i - 1;\n      break;\n    }\n    last = h;\n  }\n\
    \  if (first < 0) {\n    return -1;\n  }\n  for (int d = first; d <= first + 2;\
    \ ++d) {\n    int prior = -1, g = 0;\n    bool ok = true;\n    for (int i = 0;\
    \ i < n; ++i) {\n      if (i != d) {\n        if (prior >= 0) {\n          int\
    \ h = std::gcd(a[prior], a[i]);\n          if (g > h) {\n            ok = false;\n\
    \            break;\n          }\n          g = h;\n        }\n        prior =\
    \ i;\n      }\n    }\n    if (ok) {\n      return d;\n    }\n  }\n  return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GcdChainSingleErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GcdChainSingleErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> gcd_chain_single_erasure(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n  }\n  int n = (int)a.size(), last = 0, first = -1;\n  for\
    \ (int i = 0; i + 1 < n; ++i) {\n    int h = std::gcd(a[i], a[i + 1]);\n    if\
    \ (last > h) {\n      first = i - 1;\n      break;\n    }\n    last = h;\n  }\n\
    \  if (first < 0) {\n    return -1;\n  }\n  for (int d = first; d <= first + 2;\
    \ ++d) {\n    int prior = -1, g = 0;\n    bool ok = true;\n    for (int i = 0;\
    \ i < n; ++i) {\n      if (i != d) {\n        if (prior >= 0) {\n          int\
    \ h = std::gcd(a[prior], a[i]);\n          if (g > h) {\n            ok = false;\n\
    \            break;\n          }\n          g = h;\n        }\n        prior =\
    \ i;\n      }\n    }\n    if (ok) {\n      return d;\n    }\n  }\n  return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GcdChainSingleErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GcdChainSingleErasure.hpp
layout: document
title: "\u4E00\u70B9\u4EE5\u4E0B\u3092\u6D88\u3057\u3066\u96A3\u63A5 GCD \u5217\u3092\
  \u975E\u6E1B\u5C11\u306B\u3059\u308B"
---

正整数列から高々一点を削除し、隣接二項の最大公約数を左から並べた列を非減少にできるか調べる。

## API

`eez::daily::gcd_chain_single_erasure(a)`

削除位置、削除不要なら -1、不能なら nullopt。 正整数のみ。長さ二以下なら隣接 GCD の降下は存在しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+1))$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/GcdChainSingleErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=gcd_chain_single_erasure({6,10,7}); assert(p && *p>=0);
}
~~~

## 成立する理由

最初の GCD の降下を作る隣接三項をすべて残すと降下は必ず残る。従ってこの三候補だけを実際に飛ばし、変更によって生じた新しい辺を含めて列を検査する。

**関連問題：** [CF1980D](https://codeforces.com/contest/1980/problem/D)
