---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_01_samples.cpp
    title: tests/sequence_grid2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrossBlastWalls.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossBlastWalls.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CrossBlastWalls.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossBlastWalls.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossBlastWalls.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <iterator>\n\
    namespace eez::daily::board {\nnamespace detail {\nstruct BlastIntervals {\n \
    \   std::map<int,int> run;\n    auto containing(int x) const {\n        auto it=run.upper_bound(x);\n\
    \        if(it==run.begin()) return run.end();\n        --it;\n        return\
    \ it->second>=x?it:run.end();\n    }\n    void erase_wall(int x) {\n        int\
    \ l=x,r=x;\n        auto it=run.lower_bound(x);\n        if(it!=run.end() && it->first==x+1)\
    \ {r=it->second;it=run.erase(it);}\n        if(it!=run.begin()) {auto prev=std::prev(it);if(prev->second==x-1){l=prev->first;run.erase(prev);}}\n\
    \        run.emplace(l,r);\n    }\n};\n}\ninline std::vector<std::int64_t> cross_blast_walls(int\
    \ h,int w,const std::vector<Cell>& queries){\n    if(h<=0||w<=0) throw std::invalid_argument(\"\
    empty board\");\n    std::map<int,detail::BlastIntervals> rows,cols;\n    std::vector<std::int64_t>\
    \ answer;\n    std::int64_t left=std::int64_t(h)*w;\n    auto destroy=[&](int\
    \ i,int j){rows[i].erase_wall(j);cols[j].erase_wall(i);--left;};\n    for(auto\
    \ [i,j]:queries){\n        if(i<0||i>=h||j<0||j>=w) throw std::invalid_argument(\"\
    query out of board\");\n        auto a=rows[i].containing(j);\n        if(a==rows[i].run.end())\
    \ destroy(i,j);\n        else {\n            const auto [l,r]=*a;const auto [u,d]=*cols[j].containing(i);\n\
    \            if(l>0) destroy(i,l-1);\n            if(r+1<w) destroy(i,r+1);\n\
    \            if(u>0) destroy(u-1,j);\n            if(d+1<h) destroy(d+1,j);\n\
    \        }\n        answer.push_back(left);\n    }\n    return answer;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrossBlastWalls.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  - tests/sequence_grid2_01_samples.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrossBlastWalls.hpp
layout: document
title: "\u6307\u5B9A\u30BB\u30EB\u307E\u305F\u306F\u56DB\u65B9\u5411\u306E\u6700\u5BC4\
  \u308A\u6B8B\u5B58\u30BB\u30EB\u3092\u524A\u9664\u3059\u308B\u52D5\u7684\u500B\u6570\
  \u7BA1\u7406"
---

長方形格子の全セルが初め残存している。指定セルが残存していれば削除し、削除済みなら上下左右の各方向で最寄りの残存セルを同時に削除する。 各操作後の残存セル数を求める。

## API

`cross_blast_walls(h,w,queries)` は `vector<int64_t>` を返す。座標は `Cell{r,c}`。縦横は正の int、壁数は64ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossBlastWalls.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a = cross_blast_walls(3, 3, {{1,1},{1,1},{1,1}});
    assert((a == std::vector<std::int64_t>{8,4,4}));
}
~~~
{% endraw %}

## 正当性

各行・各列に壊れた座標の極大連続区間だけを保存する。既に壊れた位置を含む区間の左右の直外は、存在すれば必ず最寄りの壁。更新前に四候補を取り出した後、各点の両軸の区間を連結すれば同時操作と一致する。

## 計算量・制約

爆破数 $Q$ に対し時間 $O(Q\log Q)$、領域 $O(Q)$。盤の全マスは確保しない。
