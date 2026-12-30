---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailySnowMelt.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySnowMelt.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailySnowMelt.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySnowMelt.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailySnowMelt.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// At start\
    \ of day i, a new pile appears; then every live pile independently loses up to\
    \ heat[i].\ninline std::vector<std::int64_t> daily_snow_melt(const std::vector<int>\
    \ &piles,\n                                                 const std::vector<int>\
    \ &heat) {\n  if (piles.size() != heat.size()) {\n    throw std::invalid_argument(\"\
    mismatched days\");\n  }\n  if (piles.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  const int n\
    \ = static_cast<int>(piles.size());\n  std::vector<std::int64_t> prefix(n + 1),\
    \ extra(n), out(n);\n  std::vector<int> delta(n + 1);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (heat[i] < 0 || piles[i] < 0) {\n      throw std::invalid_argument(\"\
    negative snow or heat\");\n    }\n    prefix[i + 1] = prefix[i] + heat[i];\n \
    \ }\n  for (int i = 0; i < n; ++i) {\n    const auto limit = prefix[i] + piles[i];\n\
    \    const auto it = std::upper_bound(prefix.begin() + i, prefix.end(), limit);\n\
    \    const int j = static_cast<int>(it - prefix.begin()) - 1; // full melt on\
    \ [i,j)\n    ++delta[i];\n    --delta[j];\n    if (j < n) {\n      extra[j] +=\
    \ limit - prefix[j];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n;\
    \ ++i) {\n    active += delta[i];\n    out[i] = std::int64_t(active) * heat[i]\
    \ + extra[i];\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySnowMelt.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailySnowMelt.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// At start\
    \ of day i, a new pile appears; then every live pile independently loses up to\
    \ heat[i].\ninline std::vector<std::int64_t> daily_snow_melt(const std::vector<int>\
    \ &piles,\n                                                 const std::vector<int>\
    \ &heat) {\n  if (piles.size() != heat.size()) {\n    throw std::invalid_argument(\"\
    mismatched days\");\n  }\n  if (piles.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  const int n\
    \ = static_cast<int>(piles.size());\n  std::vector<std::int64_t> prefix(n + 1),\
    \ extra(n), out(n);\n  std::vector<int> delta(n + 1);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (heat[i] < 0 || piles[i] < 0) {\n      throw std::invalid_argument(\"\
    negative snow or heat\");\n    }\n    prefix[i + 1] = prefix[i] + heat[i];\n \
    \ }\n  for (int i = 0; i < n; ++i) {\n    const auto limit = prefix[i] + piles[i];\n\
    \    const auto it = std::upper_bound(prefix.begin() + i, prefix.end(), limit);\n\
    \    const int j = static_cast<int>(it - prefix.begin()) - 1; // full melt on\
    \ [i,j)\n    ++delta[i];\n    --delta[j];\n    if (j < n) {\n      extra[j] +=\
    \ limit - prefix[j];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n;\
    \ ++i) {\n    active += delta[i];\n    out[i] = std::int64_t(active) * heat[i]\
    \ + extra[i];\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DailySnowMelt.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailySnowMelt.hpp
layout: document
title: "\u5404\u6642\u523B\u306B\u8981\u7D20\u3092\u8FFD\u52A0\u3057\u5168\u6B8B\u5B58\
  \u5024\u304B\u3089\u4E00\u5B9A\u91CF\u3092\u6E1B\u7B97\u3059\u308B\u7DCF\u6E1B\u5C11\
  \u91CF"
---

時刻ごとに正の量を持つ要素を1個追加し、その時刻の指定量だけ各要素を独立に0を下限として減らす。毎時刻の総減少量を求める。

## API

`eez::daily::daily_snow_melt(piles,heat)`

日ごとの総融雪量。 体積と一日当たりの融雪上限は非負。長さ・値域不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DailySnowMelt.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=daily_snow_melt({4,2,1},{3,1,2});
    assert(x==std::vector<std::int64_t>({3,2,2}));
}
~~~

## 成立する理由

気温の累積和で各山が満額ずつ溶け続ける最長日数を二分探索する。満額の期間は山数の差分に、最後の端数はその日の値に記録する。最後に差分を累積して日ごとの総量を得る。気温0が連続する場合にも上界探索を使える。

**関連問題：** [CF923B](https://codeforces.com/problemset/problem/923/B)
