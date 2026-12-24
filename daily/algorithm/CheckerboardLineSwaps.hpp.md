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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerboardLineSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerboardLineSwaps.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerboardLineSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerboardLineSwaps.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ LineSwaps {std::vector<std::pair<int,int>> rows,columns;};\ninline std::optional<LineSwaps>\
    \ checkerboard_line_swaps(const Bits& p){\n    auto [h,w]=detail::bits(p);if(!h||!w)return\
    \ LineSwaps{};\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j)\n        if((p[i][j]!=p[i][0])!=(p[0][j]!=p[0][0]))return\
    \ {};\n    using V=std::vector<std::pair<int,int>>;\n    auto axis=[](int n,auto\
    \ at)->std::optional<V>{std::optional<V> best;\n        for(int first:{0,1}){std::vector<int>\
    \ zero,one;for(int i=0;i<n;++i){\n            int bit=at(i)-'0';if(bit!=(first^(i&1)))(bit?one:zero).push_back(i);}\n\
    \            if(zero.size()!=one.size()||(best&&best->size()<=zero.size()))continue;\n\
    \            best=V{};for(std::size_t i=0;i<one.size();++i)best->emplace_back(zero[i],one[i]);}\n\
    \        return best;};\n    auto r=axis(h,[&](int i){return p[i][0];}),c=axis(w,[&](int\
    \ j){return p[0][j];});\n    if(!r||!c)return {};\n    return LineSwaps{std::move(*r),std::move(*c)};\n\
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CheckerboardLineSwaps.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CheckerboardLineSwaps.hpp
layout: document
title: "\u884C\u4EA4\u63DB\u30FB\u5217\u4EA4\u63DB\u3067\u5E02\u677E\u6A21\u69D8\u3092\
  \u4F5C\u308B"
---

二値盤面に対し、任意の二行または任意の二列を丸ごと入れ替えて、上下左右に異なる色が並ぶ市松模様を作る。左上の色は問わない。

## API

`checkerboard_line_swaps(p)`（名前空間 `eez::daily::board`）

`optional<LineSwaps>`。`rows` と `columns` は各軸の交換対で、総数が最小。どちらを先に実行してよい。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CheckerboardLineSwaps.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=checkerboard_line_swaps({"011","011","100"});
    assert(s && s->rows.size()+s->columns.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

各セルは最初の行と列から $P_{ij}=P_{i0}\oplus P_{0j}\oplus P_{00}$ と復元できなければならない。この条件は交換で不変。成立すれば、両軸の二値列を個別に交互にすることで十分。先頭の色ごとに両方向の不一致数を数え、対で交換すれば一手で二つ直る下界を達成する。

## 計算量と契約

時間 $O(HW)$、空間 $O(H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
