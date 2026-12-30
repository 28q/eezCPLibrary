---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_01.cpp
    title: tests/sequence_grid_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeLayerPrinter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeLayerPrinter.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeLayerPrinter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeLayerPrinter.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ LayerStroke {std::int32_t color; int top,left,bottom,right;}; // half-open\n\
    // From all zero; each positive color is printed in ONE solid rectangle.\ninline\
    \ std::optional<std::vector<LayerStroke>> monochrome_layer_printer(const Matrix&\
    \ q){\n    auto [h,w]=detail::shape(q); std::map<std::int32_t,int> id; std::vector<LayerStroke>\
    \ rect;\n    for(int i=0;i<h;++i) for(int j=0;j<w;++j){\n        const auto c=q[i][j];if(c<0)throw\
    \ std::invalid_argument(\"negative paint\");if(!c)continue;\n        auto [it,is_new]=id.emplace(c,static_cast<int>(rect.size()));\n\
    \        if(is_new) rect.push_back({c,i,j,i+1,j+1});\n        else {auto& v=rect[it->second];v.left=std::min(v.left,j);v.bottom=i+1;v.right=std::max(v.right,j+1);}\n\
    \    }\n    int n=static_cast<int>(rect.size());std::vector<std::vector<int>>\
    \ adj(n);std::vector<int> degree(n),last(n,-1);\n    for(int a=0;a<n;++a){auto\
    \ [c,t,l,b,r]=rect[a];for(int i=t;i<b;++i) for(int j=l;j<r;++j){\n        if(!q[i][j])\
    \ return {};\n        if(q[i][j]==c)continue;\n        int v=id.at(q[i][j]);if(last[v]!=a){last[v]=a;adj[a].push_back(v);++degree[v];}\n\
    \    }}\n    std::queue<int> todo;for(int i=0;i<n;++i) if(!degree[i])todo.push(i);\n\
    \    std::vector<LayerStroke> out;\n    while(!todo.empty()){int u=todo.front();todo.pop();out.push_back(rect[u]);for(auto\
    \ v:adj[u])if(!--degree[v])todo.push(v);}\n    if(out.size()!=rect.size())return\
    \ {};\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeLayerPrinter.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeLayerPrinter.hpp
layout: document
title: "\u8272\u5225\u4E00\u5EA6\u306E\u9577\u65B9\u5F62\u4E0A\u66F8\u304D\u306B\u3088\
  \u308B\u76EE\u6A19\u884C\u5217\u306E\u69CB\u6210"
---

空白盤面と非負整数の目標盤面 $Q$ に対し、正の各色を高々一度、単色の長方形として重ね塗りして $Q$ を作れるかを判定する。$0$ は塗れない空白。

## API

`monochrome_layer_printer(q)`（名前空間 `eez::daily::board`）

`optional<vector<LayerStroke>>`。色と半開長方形 `{color,top,left,bottom,right}` を描画順に返す。不能なら `nullopt`。使う色は目標に現れるものだけ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeLayerPrinter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = monochrome_layer_printer({{1,1,1},{1,2,1},{1,1,1}});
    assert(plan && plan->size()==2 && plan->back().color==2);
}
~~~
{% endraw %}

## 判定の根拠

色 $x$ の見える全セルを囲む最小長方形は必ず一度塗られる。その中の別色 $y$ は $x$ より後でなければならない。空白を含む長方形、またはこの先行関係の閉路があれば不可能。なければトポロジカル順に最小長方形を塗ると各セルに最後に正しい色が残る。

## 計算量と契約

$C$ を色数、$S$ を各最小長方形の面積の和、$E$ を異なる先行関係数とする。$C\ge2$ なら時間 $O((HW+S)\log C)$、$C<2$ なら $O(HW)$。追加空間 $O(C+E)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[LeetCode 1591: Strange Printer II](https://leetcode.com/problems/strange-printer-ii/description/)。
