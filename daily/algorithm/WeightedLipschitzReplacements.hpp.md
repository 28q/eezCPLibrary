---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedLipschitzReplacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedLipschitzReplacements.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedLipschitzReplacements.hpp\"\n  \
    \           // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedLipschitzReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedLipschitzReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WeightedLipschitzRepair {\n  std::int64_t cost;\n  std::vector<int>\
    \ values;\n};\n// Replacing a point with any integer costs price[i] once.\ninline\
    \ WeightedLipschitzRepair weighted_lipschitz_replacements(const std::vector<int>\
    \ &a,\n                                                               const std::vector<int>\
    \ &price,\n                                                               int\
    \ slope) {\n  if (a.size() != price.size() || slope < 0) {\n    throw std::invalid_argument(\"\
    invalid Lipschitz input\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many points\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (!n) {\n    return {0, {}};\n  }\n  struct\
    \ Point {\n    std::int64_t x, y;\n    int i;\n  };\n  std::vector<Point> p;\n\
    \  std::vector<std::int64_t> ys;\n  std::int64_t total = 0;\n  for (int i = 0;\
    \ i < n; ++i) {\n    if (price[i] < 0) {\n      throw std::invalid_argument(\"\
    negative price\");\n    }\n    const auto t = std::int64_t(i) * slope;\n    p.push_back({t\
    \ + a[i], t - a[i], i});\n    ys.push_back(t - a[i]);\n    total += price[i];\n\
    \  }\n  // At slope zero, only equal original values can coexist; avoid comparing\n\
    \  // -a in int and use original order to break coincident coordinates.\n  std::sort(p.begin(),\
    \ p.end(), [](const auto &u, const auto &v) {\n    if (u.x != v.x) {\n      return\
    \ u.x < v.x;\n    }\n    if (u.y != v.y) {\n      return u.y < v.y;\n    }\n \
    \   return u.i < v.i;\n  });\n  std::sort(ys.begin(), ys.end());\n  ys.erase(std::unique(ys.begin(),\
    \ ys.end()), ys.end());\n  using Best = std::pair<std::int64_t, int>;\n  std::vector<Best>\
    \ bit(ys.size() + 1, {0, -1});\n  std::vector<int> pred(n, -1);\n  Best winner{0,\
    \ -1};\n  for (const auto &q : p) {\n    int t = static_cast<int>(std::lower_bound(ys.begin(),\
    \ ys.end(), q.y) - ys.begin()) + 1;\n    Best prev{0, -1};\n    for (int j = t;\
    \ j > 0; j -= j & -j) {\n      prev = std::max(prev, bit[j]);\n    }\n    pred[q.i]\
    \ = prev.second;\n    Best now{prev.first + price[q.i], q.i};\n    winner = std::max(winner,\
    \ now);\n    for (int j = t; j < static_cast<int>(bit.size()); j += j & -j) {\n\
    \      bit[j] = std::max(bit[j], now);\n    }\n  }\n  std::vector<int> keep;\n\
    \  for (int i = winner.second; i >= 0; i = pred[i]) {\n    keep.push_back(i);\n\
    \  }\n  std::reverse(keep.begin(), keep.end());\n  std::vector<int> out(n, a[keep.front()]);\n\
    \  for (std::size_t h = 1; h < keep.size(); ++h) {\n    const int l = keep[h -\
    \ 1], r = keep[h];\n    for (int i = l + 1; i <= r; ++i) {\n      const auto last\
    \ = std::int64_t(out[i - 1]);\n      out[i] = static_cast<int>(std::clamp<std::int64_t>(a[r],\
    \ last - slope, last + slope));\n    }\n  }\n  std::fill(out.begin() + keep.back(),\
    \ out.end(), a[keep.back()]);\n  return {total - winner.first, std::move(out)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedLipschitzReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedLipschitzReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WeightedLipschitzRepair {\n  std::int64_t cost;\n  std::vector<int>\
    \ values;\n};\n// Replacing a point with any integer costs price[i] once.\ninline\
    \ WeightedLipschitzRepair weighted_lipschitz_replacements(const std::vector<int>\
    \ &a,\n                                                               const std::vector<int>\
    \ &price,\n                                                               int\
    \ slope) {\n  if (a.size() != price.size() || slope < 0) {\n    throw std::invalid_argument(\"\
    invalid Lipschitz input\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many points\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (!n) {\n    return {0, {}};\n  }\n  struct\
    \ Point {\n    std::int64_t x, y;\n    int i;\n  };\n  std::vector<Point> p;\n\
    \  std::vector<std::int64_t> ys;\n  std::int64_t total = 0;\n  for (int i = 0;\
    \ i < n; ++i) {\n    if (price[i] < 0) {\n      throw std::invalid_argument(\"\
    negative price\");\n    }\n    const auto t = std::int64_t(i) * slope;\n    p.push_back({t\
    \ + a[i], t - a[i], i});\n    ys.push_back(t - a[i]);\n    total += price[i];\n\
    \  }\n  // At slope zero, only equal original values can coexist; avoid comparing\n\
    \  // -a in int and use original order to break coincident coordinates.\n  std::sort(p.begin(),\
    \ p.end(), [](const auto &u, const auto &v) {\n    if (u.x != v.x) {\n      return\
    \ u.x < v.x;\n    }\n    if (u.y != v.y) {\n      return u.y < v.y;\n    }\n \
    \   return u.i < v.i;\n  });\n  std::sort(ys.begin(), ys.end());\n  ys.erase(std::unique(ys.begin(),\
    \ ys.end()), ys.end());\n  using Best = std::pair<std::int64_t, int>;\n  std::vector<Best>\
    \ bit(ys.size() + 1, {0, -1});\n  std::vector<int> pred(n, -1);\n  Best winner{0,\
    \ -1};\n  for (const auto &q : p) {\n    int t = static_cast<int>(std::lower_bound(ys.begin(),\
    \ ys.end(), q.y) - ys.begin()) + 1;\n    Best prev{0, -1};\n    for (int j = t;\
    \ j > 0; j -= j & -j) {\n      prev = std::max(prev, bit[j]);\n    }\n    pred[q.i]\
    \ = prev.second;\n    Best now{prev.first + price[q.i], q.i};\n    winner = std::max(winner,\
    \ now);\n    for (int j = t; j < static_cast<int>(bit.size()); j += j & -j) {\n\
    \      bit[j] = std::max(bit[j], now);\n    }\n  }\n  std::vector<int> keep;\n\
    \  for (int i = winner.second; i >= 0; i = pred[i]) {\n    keep.push_back(i);\n\
    \  }\n  std::reverse(keep.begin(), keep.end());\n  std::vector<int> out(n, a[keep.front()]);\n\
    \  for (std::size_t h = 1; h < keep.size(); ++h) {\n    const int l = keep[h -\
    \ 1], r = keep[h];\n    for (int i = l + 1; i <= r; ++i) {\n      const auto last\
    \ = std::int64_t(out[i - 1]);\n      out[i] = static_cast<int>(std::clamp<std::int64_t>(a[r],\
    \ last - slope, last + slope));\n    }\n  }\n  std::fill(out.begin() + keep.back(),\
    \ out.end(), a[keep.back()]);\n  return {total - winner.first, std::move(out)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedLipschitzReplacements.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedLipschitzReplacements.hpp
layout: document
title: "\u70B9\u7F6E\u63DB\u306E\u8CBB\u7528\u3092\u6700\u5C0F\u306B\u3057\u3066\u96A3\
  \u63A5\u5DEE\u3092\u5236\u9650\u3059\u308B"
---

各点の元の値と変更単価が与えられる。一点を任意の整数に置き換え、隣接差の絶対値を $B$ 以下にする最小費用を求める。

## API

`eez::daily::weighted_lipschitz_replacements(a,price,B)`

最小費用 `cost` と編集後の `values`。 値と価格は `vector<int>`、価格と $B$ は非負。変更量に比例する費用ではない。長さ・非負条件の違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedLipschitzReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=weighted_lipschitz_replacements({1,100,3},{5,2,4},1);
    assert(x.cost==2 && x.values==std::vector<int>({1,2,3}));
}
~~~

## 成立する理由

元の値を保つ位置 $i<j$ が共存できる条件は $|a_i-a_j|\le B(j-i)$。これは $(Bi+a_i,Bi-a_i)$ の両座標が非減少であることと同値。座標を辞書順に並べ、圧縮した第2座標のFenwick木で保持価格の最大鎖を復元する。$B=0$ の同一点は元の添字で並べる。保持点の間は次の保持値へ毎回高々 $B$ だけ近づけばよい。
