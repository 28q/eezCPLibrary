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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoardParityRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardParityRepair.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardParityRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoardParityRepair.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Minimum single-cell flips for prescribed row and column XOR totals.\ninline\
    \ std::optional<std::vector<Cell>> board_parity_repair(const Bits& p,const std::string&\
    \ row,const std::string& col){\n    auto [h,w]=detail::bits(p);if(row.size()!=static_cast<std::size_t>(h)||col.size()!=static_cast<std::size_t>(w))throw\
    \ std::invalid_argument(\"parity shape\");\n    auto decode=[](char c){if(c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"invalid parity\");return c-'0';};\n    std::vector<int>\
    \ r,c,cp(w);for(int j=0;j<w;++j)cp[j]=decode(col[j]);\n    for(int i=0;i<h;++i){int\
    \ v=decode(row[i]);for(int j=0;j<w;++j){int x=p[i][j]-'0';cp[j]^=x;v^=x;}if(v)r.push_back(i);}\n\
    \    for(int j=0;j<w;++j)if(cp[j])c.push_back(j);\n    if(((r.size()^c.size())&1)||(!w&&!r.empty())||(!h&&!c.empty()))return\
    \ {};\n    std::vector<Cell> out;auto k=std::min(r.size(),c.size());for(std::size_t\
    \ i=0;i<k;++i)out.push_back({r[i],c[i]});\n    for(std::size_t i=k;i<r.size();++i)out.push_back({r[i],0});\n\
    \    for(std::size_t j=k;j<c.size();++j)out.push_back({0,c[j]});\n    return out;\n\
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoardParityRepair.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoardParityRepair.hpp
layout: document
title: "\u5404\u884C\u30FB\u5404\u5217\u306E\u5076\u5947\u3092\u6700\u5C11\u306E\u30BB\
  \u30EB\u53CD\u8EE2\u3067\u5408\u308F\u305B\u308B"
---

二値盤面と各行・各列に要求する 1 の個数の偶奇に対し、一セルずつ反転して同時に満たす最小手数を求める。

## API

`board_parity_repair(p,row,col)`（名前空間 `eez::daily::board`）

`row,col` は軸に対応する長さの `0,1` の文字列。`optional<vector<Cell>>` に最小反転列を返す。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoardParityRepair.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=board_parity_repair({"00","00"},"11","00");
    assert(p && p->size()==2);
}
~~~
{% endraw %}

## 判定の根拠

不一致行数 $R$ と不一致列数 $C$ の偶奇は同じでなければならない。双方の不一致をまず一対ずつ交点で消す。残る側は偶数本だから、もう一方の同じ一本を経由してペアずつ消せる。長さは $\max(R,C)$ で、一手で各軸の不一致を一つしか直せない下界に一致する。

## 計算量と契約

時間 $O(HW+H+W)$、追加空間 $O(H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
