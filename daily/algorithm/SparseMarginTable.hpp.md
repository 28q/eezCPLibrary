---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseMarginTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseMarginTable.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseMarginTable.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseMarginTable.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseMarginTable.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MarginEntry {std::size_t row,col;std::uint64_t value;};\ninline std::optional<std::vector<MarginEntry>>\
    \ sparse_margin_table(std::vector<std::uint64_t> rows,std::vector<std::uint64_t>\
    \ cols){\n    std::vector<MarginEntry> ans;std::size_t r=0,c=0;\n    for(;;){\n\
    \        while(r<rows.size()&&rows[r]==0)++r;\n        while(c<cols.size()&&cols[c]==0)++c;\n\
    \        if(r==rows.size()||c==cols.size())break;\n        auto v=std::min(rows[r],cols[c]);ans.push_back({r,c,v});rows[r]-=v;cols[c]-=v;\n\
    \    }\n    if(r!=rows.size()||c!=cols.size())return std::nullopt;\n    return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseMarginTable.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseMarginTable.hpp
layout: document
title: "\u884C\u548C\u3068\u5217\u548C\u3092\u6E80\u305F\u3059\u758E\u306A\u975E\u8CA0\
  \u6574\u6570\u8868\u3092\u69CB\u6210\u3059\u308B"
---

各行・各列の目標和が与えられる。それらと一致する非負整数行列を、非零セルの列として構成する。

## API

`sparse_margin_table(rows,cols)` は `optional<vector<MarginEntry>>`。各要素 `{row,col,value}`。入力・値は uint64_t。総和を64ビットに制限しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseMarginTable.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=sparse_margin_table({3,0,2},{1,4});
    assert(z && z->size()==3);
}
~~~
{% endraw %}

## 正当性

未処理の先頭行と先頭列に残る量の最小値を割り当てると、どちらかの残量が0になり、その行か列を捨てられる。総和一致なら両側が必ず尽き、不一致なら片側に正の残量が残る。

## 計算量・制約

行数 $H$、列数 $W$ として時間・領域 $O(H+W)$。非零個数は非空の場合でも高々 $H+W-1$。
