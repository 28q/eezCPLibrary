---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanBudgetLatticePoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanBudgetLatticePoints.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ManhattanBudgetLatticePoints.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanBudgetLatticePoints.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanBudgetLatticePoints.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t manhattan_budget_lattice_points(const std::vector<std::pair<int,\
    \ int>> &p,\n                                                     std::int64_t\
    \ d,\n                                                     std::size_t axis_cap\
    \ = 5000000) {\n  using I = std::int64_t;\n  using U = std::uint64_t;\n  if (p.empty()\
    \ || p.size() > 1000000 || d < 0 || d > 1000000000000LL || axis_cap > 100000000)\
    \ {\n    throw std::invalid_argument(\"points, budget or cap\");\n  }\n  int n\
    \ = p.size();\n  std::vector<int> X, Y;\n  for (auto [x, y] : p) {\n    X.push_back(x);\n\
    \    Y.push_back(y);\n  }\n  auto setup = [&](auto &v) {\n    std::sort(v.begin(),\
    \ v.end());\n    I m = v[n / 2], cost = 0;\n    for (int x : v) {\n      cost\
    \ += std::abs(I(x) - m);\n    }\n    return cost;\n  };\n  I sx = setup(X), sy\
    \ = setup(Y);\n  if (sx + sy > d) {\n    return 0;\n  }\n  auto costs = [&](const\
    \ auto &v, I initial, I cap) {\n    std::vector<I> a;\n    auto put = [&](I cost)\
    \ {\n      if (a.size() >= axis_cap) {\n        throw std::length_error(\"axis\
    \ enumeration\");\n      }\n      a.push_back(cost);\n    };\n    put(initial);\n\
    \    I mid = v[n / 2], x = mid, c = initial;\n    int j = std::upper_bound(v.begin(),\
    \ v.end(), mid) - v.begin();\n    while (true) {\n      c += 2LL * j - n;\n  \
    \    if (c > cap) {\n        break;\n      }\n      put(c);\n      ++x;\n    \
    \  while (j < n && v[j] <= x) {\n        ++j;\n      }\n    }\n    x = mid;\n\
    \    c = initial;\n    j = std::lower_bound(v.begin(), v.end(), mid) - v.begin();\n\
    \    while (true) {\n      c += n - 2LL * j;\n      if (c > cap) {\n        break;\n\
    \      }\n      put(c);\n      --x;\n      while (j > 0 && v[j - 1] >= x) {\n\
    \        --j;\n      }\n    }\n    std::sort(a.begin(), a.end());\n    return\
    \ a;\n  };\n  auto a = costs(X, sx, d - sy), b = costs(Y, sy, d - sx);\n  U ans\
    \ = 0;\n  std::size_t j = b.size();\n  for (I x : a) {\n    while (j && x + b[j\
    \ - 1] > d) {\n      --j;\n    }\n    ans += j;\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ManhattanBudgetLatticePoints.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ManhattanBudgetLatticePoints.hpp
layout: document
title: "\u8907\u6570\u306E\u7126\u70B9\u3078\u306E\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\
  \u8DDD\u96E2\u548C\u304C\u4E88\u7B97\u5185\u3068\u306A\u308B\u683C\u5B50\u70B9\u3092\
  \u6570\u3048\u308B"
---

整数座標の点列と距離予算 D に対し、全ての点へのマンハッタン距離の総和が D 以下となる格子点の個数を求める。

## API

`manhattan_budget_lattice_points(points,d,axis_cap=5000000)`。点は一個以上、予算は0以上10¹²以下。各軸が探索上限を超えたら例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ManhattanBudgetLatticePoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(manhattan_budget_lattice_points({{0,0}},2)==13);
}
~~~
{% endraw %}

## 正当性

距離和は二軸に分離できる。一次元の和は中央値で最小で、隣の座標では左右の点数だけで差分更新できる。許容範囲内の各座標の費用を集め、二軸の費用をソートして総和が予算内の組を数える。

## 計算量・制約

入力点数 $N$、二軸で実際に列挙する費用数の合計 $K$ として時間 $O(N\log N+K\log(K+1))$、空間 $O(N+K)$。
