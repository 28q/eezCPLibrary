---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonSumCoarsening.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonSumCoarsening.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonSumCoarsening.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonSumCoarsening.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonSumCoarsening.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CommonSumBlocks {\n  std::vector<int> ends_a, ends_b;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline std::optional<CommonSumBlocks> common_sum_coarsening(const\
    \ std::vector<int> &a,\n                                                     \
    \       const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  auto pref = [](const std::vector<int> &v) {\n    std::vector<L> s(v.size()\
    \ + 1);\n    for (int i = 0; i < (int)v.size(); ++i) {\n      if (v[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative item\");\n      }\n      s[i +\
    \ 1] = s[i] + v[i];\n    }\n    return s;\n  };\n  auto x = pref(a), y = pref(b);\n\
    \  if (a.empty() != b.empty() || x.back() != y.back()) {\n    return std::nullopt;\n\
    \  }\n  CommonSumBlocks z;\n  L prev = 0;\n  int i = 1, j = 1;\n  while (i < (int)a.size()\
    \ && j < (int)b.size()) {\n    if (x[i] < y[j]) {\n      ++i;\n    } else if (x[i]\
    \ > y[j]) {\n      ++j;\n    } else {\n      z.values.push_back(x[i] - prev);\n\
    \      prev = x[i];\n      z.ends_a.push_back(i++);\n      z.ends_b.push_back(j++);\n\
    \    }\n  }\n  if (!a.empty()) {\n    z.values.push_back(x.back() - prev);\n \
    \   z.ends_a.push_back((int)a.size());\n    z.ends_b.push_back((int)b.size());\n\
    \  }\n  return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonSumCoarsening.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonSumCoarsening.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CommonSumBlocks {\n  std::vector<int> ends_a, ends_b;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline std::optional<CommonSumBlocks> common_sum_coarsening(const\
    \ std::vector<int> &a,\n                                                     \
    \       const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  auto pref = [](const std::vector<int> &v) {\n    std::vector<L> s(v.size()\
    \ + 1);\n    for (int i = 0; i < (int)v.size(); ++i) {\n      if (v[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative item\");\n      }\n      s[i +\
    \ 1] = s[i] + v[i];\n    }\n    return s;\n  };\n  auto x = pref(a), y = pref(b);\n\
    \  if (a.empty() != b.empty() || x.back() != y.back()) {\n    return std::nullopt;\n\
    \  }\n  CommonSumBlocks z;\n  L prev = 0;\n  int i = 1, j = 1;\n  while (i < (int)a.size()\
    \ && j < (int)b.size()) {\n    if (x[i] < y[j]) {\n      ++i;\n    } else if (x[i]\
    \ > y[j]) {\n      ++j;\n    } else {\n      z.values.push_back(x[i] - prev);\n\
    \      prev = x[i];\n      z.ends_a.push_back(i++);\n      z.ends_b.push_back(j++);\n\
    \    }\n  }\n  if (!a.empty()) {\n    z.values.push_back(x.back() - prev);\n \
    \   z.ends_a.push_back((int)a.size());\n    z.ends_b.push_back((int)b.size());\n\
    \  }\n  return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonSumCoarsening.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonSumCoarsening.hpp
layout: document
title: "\u4E21\u5217\u306E\u96A3\u63A5\u548C\u3092\u307E\u3068\u3081\u3066\u6700\u5927\
  \u9577\u306E\u540C\u4E00\u5217\u306B\u3059\u308B"
---

二本の非負整数列で、連続した要素をまとめて和一つにできる。両方を一致させられる最大の長さと、そのまとめ方を求める。

## API

`eez::daily::common_sum_coarsening(a,b)`

共通列と各列のブロック右端。不能なら nullopt。 零要素も許す。両方空なら空列同士、一方のみ空なら不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CommonSumCoarsening.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=common_sum_coarsening({1,0,2,3},{1,2,0,3}); assert(p && p->values==std::vector<std::int64_t>({1,2,3}));
}
~~~

## 成立する理由

最大長は、同じ累積和を持つ内部境界を順序を保っていくつ対応づけられるかで決まる。累積和は非減少なので小さい側を進め、一致時は両方を採ってよい。終点だけは最後に必ず揃える。

**関連問題：** [CF1036D](https://codeforces.com/contest/1036/problem/D)
