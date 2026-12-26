---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactColorfulDeletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactColorfulDeletions.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactColorfulDeletions.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactColorfulDeletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactColorfulDeletions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\n\
    exact_colorful_deletions(const std::vector<std::pair<int, int>> &a, int k) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n\
    \    throw std::invalid_argument(\"negative deletion count\");\n  }\n  if (static_cast<std::size_t>(k)\
    \ > a.size()) {\n    return std::nullopt;\n  }\n  constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n\
    \  using E = std::pair<std::int64_t, std::int64_t>;\n  using B = std::array<E,\
    \ 2>;\n  const B none{E{neg, neg}, E{neg, neg}};\n  auto offer = [](B &b, E e)\
    \ {\n    if (b[0].second == e.second) {\n      b[0] = std::max(b[0], e);\n   \
    \   return;\n    }\n    if (b[1].second == e.second) {\n      b[1] = std::max(b[1],\
    \ e);\n    } else if (e > b[1]) {\n      b[1] = e;\n    }\n    if (b[1] > b[0])\
    \ {\n      std::swap(b[0], b[1]);\n    }\n  };\n  std::vector<B> d(k + 1, none);\n\
    \  d[0][0] = {0, neg};\n  for (auto [color, val] : a) {\n    std::vector<B> nx(k\
    \ + 1, none);\n    for (int j = 0; j <= k; ++j) {\n      if (j) {\n        nx[j]\
    \ = d[j - 1];\n      }\n      for (auto e : d[j]) {\n        if (e.first != neg\
    \ && e.second != color) {\n          offer(nx[j], {e.first + val, color});\n \
    \         break;\n        }\n      }\n    }\n    d.swap(nx);\n  }\n  if (d[k][0].first\
    \ == neg) {\n    return std::nullopt;\n  }\n  return d[k][0].first;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactColorfulDeletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactColorfulDeletions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\n\
    exact_colorful_deletions(const std::vector<std::pair<int, int>> &a, int k) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n\
    \    throw std::invalid_argument(\"negative deletion count\");\n  }\n  if (static_cast<std::size_t>(k)\
    \ > a.size()) {\n    return std::nullopt;\n  }\n  constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n\
    \  using E = std::pair<std::int64_t, std::int64_t>;\n  using B = std::array<E,\
    \ 2>;\n  const B none{E{neg, neg}, E{neg, neg}};\n  auto offer = [](B &b, E e)\
    \ {\n    if (b[0].second == e.second) {\n      b[0] = std::max(b[0], e);\n   \
    \   return;\n    }\n    if (b[1].second == e.second) {\n      b[1] = std::max(b[1],\
    \ e);\n    } else if (e > b[1]) {\n      b[1] = e;\n    }\n    if (b[1] > b[0])\
    \ {\n      std::swap(b[0], b[1]);\n    }\n  };\n  std::vector<B> d(k + 1, none);\n\
    \  d[0][0] = {0, neg};\n  for (auto [color, val] : a) {\n    std::vector<B> nx(k\
    \ + 1, none);\n    for (int j = 0; j <= k; ++j) {\n      if (j) {\n        nx[j]\
    \ = d[j - 1];\n      }\n      for (auto e : d[j]) {\n        if (e.first != neg\
    \ && e.second != color) {\n          offer(nx[j], {e.first + val, color});\n \
    \         break;\n        }\n      }\n    }\n    d.swap(nx);\n  }\n  if (d[k][0].first\
    \ == neg) {\n    return std::nullopt;\n  }\n  return d[k][0].first;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactColorfulDeletions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactColorfulDeletions.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u70B9\u6D88\u3057\u3066\u96A3\u63A5\u8272\u306E\
  \u7570\u306A\u308B\u6700\u5927\u4FA1\u5024\u5217\u3092\u6B8B\u3059"
---

各点に色と得点がある。ちょうど $K$ 点消して残りの隣接点が全て異色になるようにし、残存得点の総和を最大化する。

## API

`eez::daily::exact_colorful_deletions(items, k)`

最大残存得点、または `nullopt`。全削除の得点は 0。 色・得点は任意の int。$K<0$ は `invalid_argument`、$K>N$ は実現不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactColorfulDeletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exact_colorful_deletions({ {1,4},{1,20},{2,3} },1)==23);
}
~~~

## 成立する理由

削除済み個数ごとに、末尾色が異なる上位二つの得点だけを持つ。次点を残す場合に除外される末尾色は一種類だけなので、この二つで最良遷移を失わない。消す場合は直前の層をそのまま持ち越し、同色の同一状態は大きい得点に集約する。

**関連問題：** [ABC345E](https://atcoder.jp/contests/abc345/tasks/abc345_e)
