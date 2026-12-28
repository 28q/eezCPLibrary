---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedZigzagScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedZigzagScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SpacedZigzagScore.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedZigzagScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedZigzagScore.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <array>\n#include\
    \ <optional>\n#include <utility>\nnamespace eez::daily {\nstruct SpacedZigzagPlan\
    \ {\n  std::int64_t score;\n  std::vector<int> positions;\n};\ninline std::optional<SpacedZigzagPlan>\
    \ spaced_zigzag_score(const std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive spacing\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  auto xs = a;\n  std::sort(xs.begin(), xs.end());\n\
    \  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());\n  int n = int(a.size()),\
    \ D = int(xs.size());\n  auto rank = [&](int i) { return int(std::lower_bound(xs.begin(),\
    \ xs.end(), a[i]) - xs.begin()); };\n  using P = std::pair<std::int64_t, int>;\n\
    \  const P nil{std::numeric_limits<std::int64_t>::min(), -1};\n  std::vector<P>\
    \ tree[2] = {std::vector<P>(D + 1, nil), std::vector<P>(D + 1, nil)};\n  auto\
    \ put = [](auto &t, int j, P p) {\n    for (; j < int(t.size()); j += j & -j)\
    \ {\n      t[j] = std::max(t[j], p);\n    }\n  };\n  auto get = [&](auto &t, int\
    \ j) {\n    P v = nil;\n    for (; j; j -= j & -j) {\n      v = std::max(v, t[j]);\n\
    \    }\n    return v;\n  };\n  std::vector<std::array<std::int64_t, 2>> dp(n);\n\
    \  std::vector<std::array<int, 2>> prev(n, {-1, -1});\n  int id = 0, dir = 0;\n\
    \  for (int i = 0; i < n; ++i) {\n    if (i >= k) {\n      int j = i - k, r =\
    \ rank(j);\n      put(tree[0], r + 1, {dp[j][1], j});\n      put(tree[1], D -\
    \ r, {dp[j][0], j});\n    }\n    int r = rank(i);\n    for (int t = 0; t < 2;\
    \ ++t) {\n      P p = t ? get(tree[1], D - 1 - r) : get(tree[0], r);\n      dp[i][t]\
    \ = a[i];\n      if (p.first > 0) {\n        dp[i][t] += p.first;\n        prev[i][t]\
    \ = p.second;\n      }\n      if (dp[i][t] > dp[id][dir]) {\n        id = i;\n\
    \        dir = t;\n      }\n    }\n  }\n  SpacedZigzagPlan out{dp[id][dir], {}};\n\
    \  for (; id != -1; dir ^= 1) {\n    out.positions.push_back(id);\n    id = prev[id][dir];\n\
    \  }\n  std::reverse(out.positions.begin(), out.positions.end());\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SpacedZigzagScore.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpacedZigzagScore.hpp
layout: document
title: "\u9593\u9694\u5236\u7D04\u3064\u304D\u4EA4\u4E92\u5897\u6E1B\u90E8\u5206\u5217\
  \u306E\u8981\u7D20\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

隣り合う選択位置の間を $K$ 以上空けた非空部分列から、狭義に交互増減するものの最大和と添字列を求める。

## API

`eez::daily::spaced_zigzag_score(a,k)`

score と0始まりの positions。K は正。1項は常に可。空列は nullopt。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SpacedZigzagScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(spaced_zigzag_score({5,4,2},2)->score==7);
}
~~~

## 成立する理由

最後の増減方向別の最適部分列を持つ。候補を K 項遅らせて登録し、狭義に小さい・大きい値域の最大を二本の Fenwick 木から取得して親を逆にたどる。

**関連問題：** [LC3915](https://leetcode.com/problems/maximum-sum-of-alternating-subsequence-with-distance-at-least-k/)
