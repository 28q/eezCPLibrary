---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBreedPasture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBreedPasture.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoBreedPasture.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBreedPasture.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBreedPasture.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PastureRegions {\n  int one, two;\n};\ninline PastureRegions two_breed_pasture(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  std::vector<int>\
    \ id(n, -1), sz, col;\n  PastureRegions out{};\n  for (int s = 0; s < n; ++s)\
    \ {\n    if (id[s] >= 0) {\n      continue;\n    }\n    int t = static_cast<int>(sz.size()),\
    \ val = a[s / w][s % w];\n    std::vector<int> q{s};\n    id[s] = t;\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n      int v = q[i];\n      for (int\
    \ d = 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n\
    \        if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] < 0 && a[r][c]\
    \ == val) {\n          id[r * w + c] = t;\n          q.push_back(r * w + c);\n\
    \        }\n      }\n    }\n    sz.push_back(static_cast<int>(q.size()));\n  \
    \  col.push_back(val);\n    out.one = std::max(out.one, sz.back());\n  }\n  using\
    \ E = std::pair<int, int>;\n  std::map<E, std::vector<E>> groups;\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int u = id[r\
    \ * w + c];\n      auto edge = [&](int v) {\n        if (u != v) {\n         \
    \ groups[std::minmax(col[u], col[v])].emplace_back(u, v);\n        }\n      };\n\
    \      if (r + 1 < h) {\n        edge(id[(r + 1) * w + c]);\n      }\n      if\
    \ (c + 1 < w) {\n        edge(id[r * w + c + 1]);\n      }\n    }\n  }\n  std::vector<int>\
    \ parent(sz.size(), -1), area(sz.size());\n  for (auto const &[colors, edges]\
    \ : groups) {\n    (void)colors;\n    std::vector<int> touched;\n    auto activate\
    \ = [&](int v) {\n      if (parent[v] < 0) {\n        parent[v] = v;\n       \
    \ area[v] = sz[v];\n        touched.push_back(v);\n      }\n    };\n    auto root\
    \ = [&](int v) {\n      while (v != parent[v]) {\n        parent[v] = parent[parent[v]];\n\
    \        v = parent[v];\n      }\n      return v;\n    };\n    for (auto [u, v]\
    \ : edges) {\n      activate(u);\n      activate(v);\n      u = root(u);\n   \
    \   v = root(v);\n      if (u != v) {\n        if (area[u] < area[v]) {\n    \
    \      std::swap(u, v);\n        }\n        parent[v] = u;\n        area[u] +=\
    \ area[v];\n        out.two = std::max(out.two, area[u]);\n      }\n    }\n  \
    \  for (int v : touched) {\n      parent[v] = -1;\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoBreedPasture.hpp
  requiredBy:
  - tests/sequence_grid2_11_samples.cpp
  - tests/sequence_grid2_11.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoBreedPasture.hpp
layout: document
title: "\u540C\u4E00\u30E9\u30D9\u30EB\u307E\u305F\u306F\u3061\u3087\u3046\u3069\u4E8C\
  \u7A2E\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306A\u308B\u6700\u5927\u9023\u7D50\u9818\
  \u57DF"
---

ラベル付き格子盤で、1種類だけのセルからなる最大の4連結領域と、ちょうど2種類を両方含む最大の4連結領域を求める。

## API

`two_breed_pasture(a)`。色は任意の32bit整数。二色の候補がないとき、単色答えを二色答えに流用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoBreedPasture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=two_breed_pasture({{1,1,2},{3,2,2}});
    assert(v.one==3 && v.two==5);
}
~~~
{% endraw %}

## 正当性

まず同色成分を1頂点に縮約し面積を重みにする。境界を両側のラベルの無順序対で分類すると、ある二色で使える全辺が一つのグループにそろう。そのグループ内だけを連結して成分重みを最大化する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、領域 $O(S)$。
