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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicSubsequencePadding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicSubsequencePadding.hpp
  bundledCode: "#line 2 \"daily/algorithm/PeriodicSubsequencePadding.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicSubsequencePadding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicSubsequencePadding.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct PeriodicPadding {\n  std::vector<int>\
    \ period;\n  std::vector<std::int64_t> retained;\n  std::int64_t length;\n};\n\
    // Compact output: prefix of infinite period; retained[i] is the location of the\
    \ old item i.\ninline std::optional<PeriodicPadding> periodic_subsequence_padding(const\
    \ std::vector<int> &a,\n                                                     \
    \              int k) {\n  if (k < 1) {\n    throw std::invalid_argument(\"positive\
    \ window required\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  if (a.empty())\
    \ {\n    return PeriodicPadding{{}, {}, 0};\n  }\n  if (a.size() < static_cast<std::size_t>(k))\
    \ {\n    return PeriodicPadding{a,\n                           [&] {\n       \
    \                      std::vector<std::int64_t> v(a.size());\n              \
    \               for (std::size_t i = 0; i < v.size(); ++i) {\n               \
    \                v[i] = static_cast<std::int64_t>(i);\n                      \
    \       }\n                             return v;\n                          \
    \ }(),\n                           static_cast<std::int64_t>(a.size())};\n  }\n\
    \  std::map<int, int> pos;\n  std::vector<int> period;\n  for (int x : a) {\n\
    \    if (!pos.count(x)) {\n      if (static_cast<int>(period.size()) == k) {\n\
    \        return std::nullopt;\n      }\n      pos[x] = static_cast<int>(period.size());\n\
    \      period.push_back(x);\n    }\n  }\n  period.resize(k, a.front()); // fixed\
    \ canonical embedding; not necessarily shortest\n  std::vector<std::int64_t> where;\n\
    \  std::int64_t next = 0;\n  for (int x : a) {\n    auto at = next / k * k + pos[x];\n\
    \    if (at < next) {\n      at += k;\n    }\n    where.push_back(at);\n    next\
    \ = at + 1;\n  }\n  return PeriodicPadding{std::move(period), std::move(where),\
    \ next};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicSubsequencePadding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicSubsequencePadding.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct PeriodicPadding {\n  std::vector<int>\
    \ period;\n  std::vector<std::int64_t> retained;\n  std::int64_t length;\n};\n\
    // Compact output: prefix of infinite period; retained[i] is the location of the\
    \ old item i.\ninline std::optional<PeriodicPadding> periodic_subsequence_padding(const\
    \ std::vector<int> &a,\n                                                     \
    \              int k) {\n  if (k < 1) {\n    throw std::invalid_argument(\"positive\
    \ window required\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  if (a.empty())\
    \ {\n    return PeriodicPadding{{}, {}, 0};\n  }\n  if (a.size() < static_cast<std::size_t>(k))\
    \ {\n    return PeriodicPadding{a,\n                           [&] {\n       \
    \                      std::vector<std::int64_t> v(a.size());\n              \
    \               for (std::size_t i = 0; i < v.size(); ++i) {\n               \
    \                v[i] = static_cast<std::int64_t>(i);\n                      \
    \       }\n                             return v;\n                          \
    \ }(),\n                           static_cast<std::int64_t>(a.size())};\n  }\n\
    \  std::map<int, int> pos;\n  std::vector<int> period;\n  for (int x : a) {\n\
    \    if (!pos.count(x)) {\n      if (static_cast<int>(period.size()) == k) {\n\
    \        return std::nullopt;\n      }\n      pos[x] = static_cast<int>(period.size());\n\
    \      period.push_back(x);\n    }\n  }\n  period.resize(k, a.front()); // fixed\
    \ canonical embedding; not necessarily shortest\n  std::vector<std::int64_t> where;\n\
    \  std::int64_t next = 0;\n  for (int x : a) {\n    auto at = next / k * k + pos[x];\n\
    \    if (at < next) {\n      at += k;\n    }\n    where.push_back(at);\n    next\
    \ = at + 1;\n  }\n  return PeriodicPadding{std::move(period), std::move(where),\
    \ next};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicSubsequencePadding.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicSubsequencePadding.hpp
layout: document
title: "\u6574\u6570\u3092\u633F\u5165\u3057\u3066\u56FA\u5B9A\u5E45\u306E\u7A93\u548C\
  \u304C\u7B49\u3057\u3044\u5217\u3092\u4F5C\u308B"
---

元列を部分列として保ったまま整数を挿入する。長さ $K$ の窓の和がどこでも等しくなる列を一つ構成する。

## API

`eez::daily::periodic_subsequence_padding(a,k)`

周期 `period`、元要素の出力位置 `retained`、展開長 `length`。不能なら `nullopt`。 挿入値には元列の値だけを使う。最短長は保証しない。長さ $K$ 未満では元列をそのまま返す。負数・重複可。$K>0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $N\ge K$ では $O(N\log K)$（$K=1$ では $O(N)$） 時間、$O(N+K)$ 空間。$N<K$ は $O(N)$ 時間・空間。出力長は最大 $NK$ だが展開不要。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicSubsequencePadding.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=periodic_subsequence_padding({3,1,1,3},2);
    assert(x && x->length==5 && x->retained==std::vector<std::int64_t>({0,1,3,4}));
}
~~~

## 成立する理由

一定窓和と $x_i=x_{i+K}$ は隣接する窓の差を取って同値。したがって $N\ge K$ なら相異なる元要素が $K$ 種以下であることが必要。種類を一回ずつ含む長さ $K$ の周期を繰り返し、元要素を順に貪欲に配置すれば十分。

**関連問題：** [CF1348B](https://codeforces.com/problemset/problem/1348/B)
