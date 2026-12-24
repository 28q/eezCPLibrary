---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_02.cpp
    title: tests/sequence_grid_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalBoardShifts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalBoardShifts.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalBoardShifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalBoardShifts.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Each returned (r,c) means q[i][j]=p[(i+r)%H][(j+c)%W].\ninline std::vector<Cell>\
    \ toroidal_board_shifts(const Matrix& p,const Matrix& q){\n    auto s=detail::shape(p);if(detail::shape(q)!=s)return\
    \ {};\n    auto [h,w]=s;if(!h||!w)return {{0,0}};\n    bool tr=h>w;if(tr)std::swap(h,w);\n\
    \    auto at=[&](const Matrix& g,int i,int j){return tr?g[j][i]:g[i][j];};std::vector<int>\
    \ fail(w);\n    auto same=[&](int a,int b){for(int i=0;i<h;++i)if(at(q,i,a)!=at(q,i,b))return\
    \ false;return true;};\n    for(int i=1,k=0;i<w;++i){while(k&&!same(i,k))k=fail[k-1];if(same(i,k))++k;fail[i]=k;}\n\
    \    std::vector<Cell> out;\n    for(int r=0;r<h;++r){auto eq=[&](int a,int b){for(int\
    \ i=0;i<h;++i)if(at(p,i>=h-r?i-(h-r):i+r,a)!=at(q,i,b))return false;return true;};\n\
    \        int k=0;for(std::int64_t t=0;t<2LL*w-1;++t){int a=static_cast<int>(t%w);\n\
    \            while(k&&!eq(a,k))k=fail[k-1];\n            if(eq(a,k))++k;\n   \
    \         if(k==w){int c=static_cast<int>(t+1-w);out.push_back(tr?Cell{c,r}:Cell{r,c});k=fail[k-1];}}}\n\
    \    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ToroidalBoardShifts.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToroidalBoardShifts.hpp
layout: document
title: "\u30C8\u30FC\u30E9\u30B9\u5E73\u884C\u79FB\u52D5\u3067\u4E00\u81F4\u3059\u308B\
  \u305A\u308C\u3092\u3059\u3079\u3066\u6C42\u3081\u308B"
---

同じ形の整数行列 $P,Q$ に対し、全体を上下・左右へ循環移動して $Q$ に一致する行ずれ・列ずれをすべて求める。

## API

`toroidal_board_shifts(p,q)`（名前空間 `eez::daily::board`）

`vector<Cell>` の `{r,c}` は $Q_{ij}=P_{(i+r)\bmod H,(j+c)\bmod W}$ を表す。一致方法なしなら空。空の同形盤面は恒等移動 `{0,0}` の一件。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToroidalBoardShifts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=toroidal_board_shifts({{1,2,3}},{{2,3,1}});
    assert(v.size()==1 && v.front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

必要なら転置して行数を短辺とする。行ずれを固定し、各列全体を一文字とみなすと、列ずれ候補は二重化した元の列列に現れる目標列列の一致位置。KMP の文字比較で列の全成分を直接比較し、ハッシュ衝突なしですべて列挙する。

## 計算量と契約

時間 $O(HW\min(H,W))$、出力を除く空間 $O(\max(H,W))$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
