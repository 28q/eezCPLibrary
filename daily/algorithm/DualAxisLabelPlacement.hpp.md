---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_02.cpp
    title: tests/sequence_grid2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DualAxisLabelPlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualAxisLabelPlacement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DualAxisLabelPlacement.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DualAxisLabelPlacement.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualAxisLabelPlacement.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/TopologicalSort.hpp\"\
    \nnamespace eez::daily::board {\ninline std::optional<std::vector<Cell>> dual_axis_label_placement(int\
    \ n,const std::vector<std::pair<int,int>>& above,const std::vector<std::pair<int,int>>&\
    \ left){\n    if(n<0)throw std::invalid_argument(\"negative size\");\n    auto\
    \ axis=[&](const auto& edges){\n        std::vector<std::vector<int>> adj(n);\n\
    \        for(auto [u,v]:edges){if(u<0||v<0||u>=n||v>=n)throw std::invalid_argument(\"\
    label\");adj[u].push_back(v);}\n        return eez::daily::topological_sort(adj);\n\
    \    };\n    auto r=axis(above),c=axis(left);\n    if(!r.acyclic()||!c.acyclic())return\
    \ std::nullopt;\n    std::vector<Cell> out(n);for(int i=0;i<n;++i){out[r.order[i]].r=i;out[c.order[i]].c=i;}\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/algorithm/DualAxisLabelPlacement.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DualAxisLabelPlacement.hpp
layout: document
title: "\u4E0A\u4E0B\u3068\u5DE6\u53F3\u306E\u9806\u5E8F\u5236\u7D04\u3092\u6E80\u305F\
  \u3059\u30E9\u30D9\u30EB\u306E\u5EA7\u6A19\u3092\u4F5C\u308B"
---

相異なる N ラベルを N 行 N 列に、一行一列につき一つずつ配置する。上下関係・左右関係として指定された厳密な先行制約をすべて満たす座標を求める。

## API

`dual_axis_label_placement(n,above,left)`。各対 `{a,b}` は a が b より上（左）。ラベルは $[0,N)$。空きセルを格納せずラベル順の座標を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualAxisLabelPlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=dual_axis_label_placement(3,{{0,2}},{{2,0}});
    assert(p && (*p)[0].r<(*p)[2].r && (*p)[2].c<(*p)[0].c);
}
~~~
{% endraw %}

## 正当性

どちらかの軸に閉路があれば厳密な先行関係と矛盾する。両方が非巡回なら、各軸でトポロジカル順の位置を座標に選ぶと、重なりなくすべての制約を満たす。

## 計算量・制約

制約数合計 $M$ に対し時間・領域 $O(N+M)$。座標の行列展開は不要。
