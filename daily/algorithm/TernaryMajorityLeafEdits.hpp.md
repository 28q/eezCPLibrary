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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryMajorityLeafEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryMajorityLeafEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryMajorityLeafEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryMajorityLeafEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MajorityLeafPlan {\n  std::int64_t\
    \ cost;\n  std::vector<int> indices;\n};\ninline MajorityLeafPlan ternary_majority_leaf_edits(const\
    \ std::vector<int> &a,\n                                                    const\
    \ std::vector<int> &price, int target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || a.size() != price.size() || (target != 0 && target != 1)) {\n    throw std::invalid_argument(\"\
    invalid leaves or target\");\n  }\n  struct Node {\n    int val;\n    std::array<std::int64_t,\
    \ 2> cost;\n  };\n  std::vector<std::vector<Node>> layers(1);\n  for (int i =\
    \ 0; i < (int)a.size(); ++i) {\n    if ((a[i] != 0 && a[i] != 1) || price[i] <\
    \ 0) {\n      throw std::invalid_argument(\"invalid bit or cost\");\n    }\n \
    \   layers[0].push_back({a[i], {a[i] ? price[i] : 0, a[i] ? 0 : price[i]}});\n\
    \  }\n  while (layers.back().size() > 1) {\n    const auto &row = layers.back();\n\
    \    if (row.size() % 3) {\n      throw std::invalid_argument(\"length not a power\
    \ of three\");\n    }\n    std::vector<Node> next;\n    for (std::size_t i = 0;\
    \ i < row.size(); i += 3) {\n      Node v{};\n      v.val = (row[i].val + row[i\
    \ + 1].val + row[i + 2].val >= 2);\n      for (int b = 0; b < 2; ++b) {\n    \
    \    auto u = row[i].cost[b], w = row[i + 1].cost[b], z = row[i + 2].cost[b];\n\
    \        v.cost[b] = u + w + z - std::max({u, w, z});\n      }\n      next.push_back(v);\n\
    \    }\n    layers.push_back(std::move(next));\n  }\n  MajorityLeafPlan ans{layers.back()[0].cost[target],\
    \ {}};\n  auto rec = [&](auto &&self, int t, int j) -> void {\n    const auto\
    \ &v = layers[t][j];\n    if (v.val == target) {\n      return;\n    }\n    if\
    \ (!t) {\n      ans.indices.push_back(j);\n      return;\n    }\n    std::array<int,\
    \ 3> ix = {3 * j, 3 * j + 1, 3 * j + 2};\n    std::sort(ix.begin(), ix.end(),\
    \ [&](int x, int y) {\n      return std::pair(layers[t - 1][x].cost[target], x)\
    \ <\n             std::pair(layers[t - 1][y].cost[target], y);\n    });\n    self(self,\
    \ t - 1, ix[0]);\n    self(self, t - 1, ix[1]);\n  };\n  rec(rec, (int)layers.size()\
    \ - 1, 0);\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryMajorityLeafEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryMajorityLeafEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MajorityLeafPlan {\n  std::int64_t\
    \ cost;\n  std::vector<int> indices;\n};\ninline MajorityLeafPlan ternary_majority_leaf_edits(const\
    \ std::vector<int> &a,\n                                                    const\
    \ std::vector<int> &price, int target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || a.size() != price.size() || (target != 0 && target != 1)) {\n    throw std::invalid_argument(\"\
    invalid leaves or target\");\n  }\n  struct Node {\n    int val;\n    std::array<std::int64_t,\
    \ 2> cost;\n  };\n  std::vector<std::vector<Node>> layers(1);\n  for (int i =\
    \ 0; i < (int)a.size(); ++i) {\n    if ((a[i] != 0 && a[i] != 1) || price[i] <\
    \ 0) {\n      throw std::invalid_argument(\"invalid bit or cost\");\n    }\n \
    \   layers[0].push_back({a[i], {a[i] ? price[i] : 0, a[i] ? 0 : price[i]}});\n\
    \  }\n  while (layers.back().size() > 1) {\n    const auto &row = layers.back();\n\
    \    if (row.size() % 3) {\n      throw std::invalid_argument(\"length not a power\
    \ of three\");\n    }\n    std::vector<Node> next;\n    for (std::size_t i = 0;\
    \ i < row.size(); i += 3) {\n      Node v{};\n      v.val = (row[i].val + row[i\
    \ + 1].val + row[i + 2].val >= 2);\n      for (int b = 0; b < 2; ++b) {\n    \
    \    auto u = row[i].cost[b], w = row[i + 1].cost[b], z = row[i + 2].cost[b];\n\
    \        v.cost[b] = u + w + z - std::max({u, w, z});\n      }\n      next.push_back(v);\n\
    \    }\n    layers.push_back(std::move(next));\n  }\n  MajorityLeafPlan ans{layers.back()[0].cost[target],\
    \ {}};\n  auto rec = [&](auto &&self, int t, int j) -> void {\n    const auto\
    \ &v = layers[t][j];\n    if (v.val == target) {\n      return;\n    }\n    if\
    \ (!t) {\n      ans.indices.push_back(j);\n      return;\n    }\n    std::array<int,\
    \ 3> ix = {3 * j, 3 * j + 1, 3 * j + 2};\n    std::sort(ix.begin(), ix.end(),\
    \ [&](int x, int y) {\n      return std::pair(layers[t - 1][x].cost[target], x)\
    \ <\n             std::pair(layers[t - 1][y].cost[target], y);\n    });\n    self(self,\
    \ t - 1, ix[0]);\n    self(self, t - 1, ix[1]);\n  };\n  rec(rec, (int)layers.size()\
    \ - 1, 0);\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TernaryMajorityLeafEdits.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TernaryMajorityLeafEdits.hpp
layout: document
title: "\u4E09\u3064\u7D44\u591A\u6570\u6C7A\u306E\u6839\u3092\u6307\u5B9A\u5024\u306B\
  \u3059\u308B\u6700\u5C0F\u8CBB\u7528\u306E\u8449\u53CD\u8EE2"
---

長さが三の冪の二値列を連続する三つごとの多数決で縮め、最後の一点を得る。各点に反転費用があるとき、結果を指定ビットにする最小費用と変更する葉を求める。

## API

`eez::daily::ternary_majority_leaf_edits(bits,price,target)`

最小費用と反転する0始まりの葉。 長さ一を許す。費用は非負、目標と葉は0または1。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TernaryMajorityLeafEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ternary_majority_leaf_edits({1,1,0},{8,2,7},0); assert(p.cost==2 && p.indices==std::vector<int>{1});
}
~~~

## 成立する理由

親を値 $b$ にするには、三つの子のうち少なくとも二つを $b$ にすればよい。未選択の子は変更しなくてよいから、子の最小費用のうち安い二つの合計が達成可能な下界。その選択を葉まで逆にたどる。

**関連問題：** [ABC391E](https://atcoder.jp/contests/abc391/tasks/abc391_e)
