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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastPrefixSumsMonotoneFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPrefixSumsMonotoneFill.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastPrefixSumsMonotoneFill.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPrefixSumsMonotoneFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastPrefixSumsMonotoneFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nlast_prefix_sums_monotone_fill(int\
    \ n, const std::vector<int> &s) {\n  if (n < 1 || s.empty() || s.size() > static_cast<std::size_t>(n))\
    \ {\n    throw std::invalid_argument(\"invalid prefix count\");\n  }\n  if (n\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many values\");\n  }\n  const int m = n - static_cast<int>(s.size()) + 1;\n\
    \  std::int64_t floor = std::int64_t(s.front()) / m, rem = std::int64_t(s.front())\
    \ % m;\n  if (rem < 0) {\n    --floor;\n    rem += m;\n  }\n  std::vector<std::int64_t>\
    \ x(n);\n  for (int i = 0; i < m; ++i) {\n    x[i] = floor + (i >= m - rem);\n\
    \  }\n  for (std::size_t i = 1; i < s.size(); ++i) {\n    x[m + static_cast<int>(i)\
    \ - 1] = std::int64_t(s[i]) - s[i - 1];\n  }\n  if (!std::is_sorted(x.begin(),\
    \ x.end())) {\n    return std::nullopt;\n  }\n  return x;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPrefixSumsMonotoneFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastPrefixSumsMonotoneFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nlast_prefix_sums_monotone_fill(int\
    \ n, const std::vector<int> &s) {\n  if (n < 1 || s.empty() || s.size() > static_cast<std::size_t>(n))\
    \ {\n    throw std::invalid_argument(\"invalid prefix count\");\n  }\n  if (n\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many values\");\n  }\n  const int m = n - static_cast<int>(s.size()) + 1;\n\
    \  std::int64_t floor = std::int64_t(s.front()) / m, rem = std::int64_t(s.front())\
    \ % m;\n  if (rem < 0) {\n    --floor;\n    rem += m;\n  }\n  std::vector<std::int64_t>\
    \ x(n);\n  for (int i = 0; i < m; ++i) {\n    x[i] = floor + (i >= m - rem);\n\
    \  }\n  for (std::size_t i = 1; i < s.size(); ++i) {\n    x[m + static_cast<int>(i)\
    \ - 1] = std::int64_t(s[i]) - s[i - 1];\n  }\n  if (!std::is_sorted(x.begin(),\
    \ x.end())) {\n    return std::nullopt;\n  }\n  return x;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LastPrefixSumsMonotoneFill.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastPrefixSumsMonotoneFill.hpp
layout: document
title: "\u672B\u5C3E\u5074\u306E\u7D2F\u7A4D\u548C\u3092\u6307\u5B9A\u3057\u3066\u975E\
  \u6E1B\u5C11\u5217\u3092\u69CB\u6210\u3059\u308B"
---

長さ $N$ と最後の $K$ 個の累積和に一致する非減少整数列を一つ求める。

## API

`eez::daily::last_prefix_sums_monotone_fill(n,s)`

実現列（64ビット）。不能なら `nullopt`。 $1\le K\le N$。入力の累積和は32ビット符号付き整数。指定個数の範囲外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LastPrefixSumsMonotoneFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=last_prefix_sums_monotone_fill(4,{-3,-2,0});
    assert(x && *x==std::vector<std::int64_t>({-2,-1,1,2}));
}
~~~

## 成立する理由

未知の先頭 $m=N-K+1$ 項の総和は初観測値。残りは累積和の差で決まる。未指定部分には床平均・天井平均をこの順で配ると最大項が最小になり、後続と接続できるならこの構成で必ず接続できる。負数の床除算にも対応する。

**関連問題：** [CF1738B](https://codeforces.com/problemset/problem/1738/B)
