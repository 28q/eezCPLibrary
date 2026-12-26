---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairEndpointWindowSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairEndpointWindowSpectrum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairEndpointWindowSpectrum.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairEndpointWindowSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairEndpointWindowSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ pair_endpoint_window_spectrum(int m,\n                                     \
    \                 const std::vector<std::pair<int, int>> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (m < 0) {\n    throw std::invalid_argument(\"\
    negative line length\");\n  }\n  if (m > std::numeric_limits<int>::max() / 2)\
    \ {\n    throw std::length_error(\"line too long\");\n  }\n  std::vector<std::vector<int>>\
    \ ids(m);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [x, y] = a[i];\n\
    \    if (x < 0 || x >= m || y < 0 || y >= m) {\n      throw std::invalid_argument(\"\
    invalid endpoint\");\n    }\n    ids[x].push_back(i);\n    ids[y].push_back(i);\n\
    \  }\n  std::vector<int> out(m + 1);\n  if (a.empty()) {\n    for (int d = 1;\
    \ d <= m; ++d) {\n      out[d] = m - d + 1;\n    }\n    return out;\n  }\n  std::vector<int>\
    \ hit(a.size()), diff(m + 2);\n  int matched = 0, r = 0;\n  for (int l = 0; l\
    \ < m; ++l) {\n    while (r < m && matched < (int)a.size()) {\n      for (int\
    \ id : ids[r++]) {\n        matched += !hit[id]++;\n      }\n    }\n    if (matched\
    \ < (int)a.size()) {\n      break;\n    }\n    ++diff[r - l];\n    --diff[m -\
    \ l + 1];\n    for (int id : ids[l]) {\n      matched -= !--hit[id];\n    }\n\
    \  }\n  for (int d = 1; d <= m; ++d) {\n    out[d] = out[d - 1] + diff[d];\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairEndpointWindowSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairEndpointWindowSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ pair_endpoint_window_spectrum(int m,\n                                     \
    \                 const std::vector<std::pair<int, int>> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (m < 0) {\n    throw std::invalid_argument(\"\
    negative line length\");\n  }\n  if (m > std::numeric_limits<int>::max() / 2)\
    \ {\n    throw std::length_error(\"line too long\");\n  }\n  std::vector<std::vector<int>>\
    \ ids(m);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [x, y] = a[i];\n\
    \    if (x < 0 || x >= m || y < 0 || y >= m) {\n      throw std::invalid_argument(\"\
    invalid endpoint\");\n    }\n    ids[x].push_back(i);\n    ids[y].push_back(i);\n\
    \  }\n  std::vector<int> out(m + 1);\n  if (a.empty()) {\n    for (int d = 1;\
    \ d <= m; ++d) {\n      out[d] = m - d + 1;\n    }\n    return out;\n  }\n  std::vector<int>\
    \ hit(a.size()), diff(m + 2);\n  int matched = 0, r = 0;\n  for (int l = 0; l\
    \ < m; ++l) {\n    while (r < m && matched < (int)a.size()) {\n      for (int\
    \ id : ids[r++]) {\n        matched += !hit[id]++;\n      }\n    }\n    if (matched\
    \ < (int)a.size()) {\n      break;\n    }\n    ++diff[r - l];\n    --diff[m -\
    \ l + 1];\n    for (int id : ids[l]) {\n      matched -= !--hit[id];\n    }\n\
    \  }\n  for (int d = 1; d <= m; ++d) {\n    out[d] = out[d - 1] + diff[d];\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairEndpointWindowSpectrum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairEndpointWindowSpectrum.hpp
layout: document
title: "\u5404\u7D44\u306E\u3069\u3061\u3089\u304B\u4E00\u7AEF\u3092\u6B8B\u3059\u533A\
  \u9593\u306E\u500B\u6570\u3092\u9577\u3055\u5225\u306B\u6C42\u3081\u308B"
---

$M$ 個の並んだ位置と、位置の組が与えられる。両端から削って一つの非空区間を残し、どの組も少なくとも片方を残す。各区間長について選び方を数える。

## API

`eez::daily::pair_endpoint_window_spectrum(m,pairs)`

長さ $d$ の個数を `result[d]` に返す（`result[0]=0`）。 端点は0始まり。同一位置同士の組と重複した組を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M+N)$ 時間・空間（$N$ は組数）。

## 使用例

~~~cpp
#include "daily/algorithm/PairEndpointWindowSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=pair_endpoint_window_spectrum(3,{ {0,2} }); assert((p==std::vector<int>{0,2,2,1}));
}
~~~

## 成立する理由

各左端に対して、全組を満たす最小右端は単調に進む。出入りする点に接続する各組の被覆数を更新する。ある右端で成立すればそれ以上でも成立するので長さの連続範囲に一括で一を加える。

**関連問題：** [ABC260E](https://atcoder.jp/contests/abc260/tasks/abc260_e)
