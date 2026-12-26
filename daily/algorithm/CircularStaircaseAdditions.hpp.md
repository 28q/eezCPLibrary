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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularStaircaseAdditions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularStaircaseAdditions.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularStaircaseAdditions.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularStaircaseAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularStaircaseAdditions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Place (1,2,...,N) starting at any position, wrapping. Each count is forced.\n\
    inline std::optional<std::vector<std::int64_t>>\ncircular_staircase_additions(const\
    \ std::vector<int> &p, const std::vector<int> &q) {\n  if (p.size() != q.size())\
    \ {\n    throw std::invalid_argument(\"lengths differ\");\n  }\n  if (p.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many values\");\n  }\n  const int n = static_cast<int>(p.size());\n\
    \  if (!n) {\n    return std::vector<std::int64_t>{};\n  }\n  std::vector<std::int64_t>\
    \ d(n), out(n);\n  std::int64_t sum = 0;\n  for (int i = 0; i < n; ++i) {\n  \
    \  d[i] = std::int64_t(q[i]) - p[i];\n    if (d[i] < 0) {\n      return std::nullopt;\n\
    \    }\n    sum += d[i];\n  }\n  const auto volume = std::int64_t(n) * (n + 1)\
    \ / 2;\n  if (sum % volume) {\n    return std::nullopt;\n  }\n  const auto moves\
    \ = sum / volume;\n  for (int i = 0; i < n; ++i) {\n    const auto z = moves -\
    \ (d[i] - d[i ? i - 1 : n - 1]);\n    if (z < 0 || z % n) {\n      return std::nullopt;\n\
    \    }\n    out[i] = z / n;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularStaircaseAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularStaircaseAdditions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Place (1,2,...,N) starting at any position, wrapping. Each count is forced.\n\
    inline std::optional<std::vector<std::int64_t>>\ncircular_staircase_additions(const\
    \ std::vector<int> &p, const std::vector<int> &q) {\n  if (p.size() != q.size())\
    \ {\n    throw std::invalid_argument(\"lengths differ\");\n  }\n  if (p.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many values\");\n  }\n  const int n = static_cast<int>(p.size());\n\
    \  if (!n) {\n    return std::vector<std::int64_t>{};\n  }\n  std::vector<std::int64_t>\
    \ d(n), out(n);\n  std::int64_t sum = 0;\n  for (int i = 0; i < n; ++i) {\n  \
    \  d[i] = std::int64_t(q[i]) - p[i];\n    if (d[i] < 0) {\n      return std::nullopt;\n\
    \    }\n    sum += d[i];\n  }\n  const auto volume = std::int64_t(n) * (n + 1)\
    \ / 2;\n  if (sum % volume) {\n    return std::nullopt;\n  }\n  const auto moves\
    \ = sum / volume;\n  for (int i = 0; i < n; ++i) {\n    const auto z = moves -\
    \ (d[i] - d[i ? i - 1 : n - 1]);\n    if (z < 0 || z % n) {\n      return std::nullopt;\n\
    \    }\n    out[i] = z / n;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularStaircaseAdditions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularStaircaseAdditions.hpp
layout: document
title: "\u5186\u74B0\u306B\u968E\u6BB5\u72B6\u306E\u52A0\u7B97\u3092\u91CD\u306D\u3066\
  \u76EE\u6A19\u5217\u3092\u4F5C\u308B"
---

整数列 $P,Q$ に対して、円環上の好きな位置から順に $1,2,\ldots,N$ を全周に加算して $Q$ を作れるか判定する。

## API

`eez::daily::circular_staircase_additions(p,q)`

開始位置別の非負の使用回数。不能なら `nullopt`。 長さの不一致は `invalid_argument`。空列の答えは空列。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularStaircaseAdditions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=circular_staircase_additions({0,0,0},{3,1,2});
    assert(x && *x==std::vector<std::int64_t>({0,1,0}));
}
~~~

## 成立する理由

全体の増加量から操作回数 $T$ は一意。$d_i=Q_i-P_i$ とすると、隣接差は $d_i-d_{i-1}=T-Nc_i$（$c_i$ は位置 $i$ で1を足す回数）。各 $c_i$ が非負整数なら和は $T$。構成結果は目標と全隣接差および総和が一致するので十分。

**関連問題：** [AGC010 B](https://atcoder.jp/contests/agc010/tasks/agc010_b)
