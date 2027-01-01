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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StraightRunRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightRunRepair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StraightRunRepair.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightRunRepair.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightRunRepair.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RunRepair {int repairs; Cell begin; bool vertical;};\ninline std::optional<RunRepair>\
    \ straight_run_repair(const Bits& g,int k){\n    auto [h,w]=detail::shape(g);if(k<=0)throw\
    \ std::invalid_argument(\"nonpositive length\");\n    std::optional<RunRepair>\
    \ best;\n    for(int vert=0;vert<2;++vert){\n        int lines=vert?w:h,len=vert?h:w;\n\
    \        for(int a=0;a<lines;++a){\n            int holes=0,blocked=0;\n     \
    \       auto at=[&](int b){return vert?g[b][a]:g[a][b];};\n            for(int\
    \ b=0;b<len;++b){\n                char z=at(b);if(z!='x'&&z!='.'&&z!='o')throw\
    \ std::invalid_argument(\"invalid mark\");\n                holes+=z=='.';blocked+=z=='x';\n\
    \                if(b>=k){z=at(b-k);holes-=z=='.';blocked-=z=='x';}\n        \
    \        if(b>=k-1&&!blocked&&(!best||holes<best->repairs)){\n               \
    \     best=RunRepair{holes,vert?Cell{b-k+1,a}:Cell{a,b-k+1},vert!=0};\n      \
    \          }\n            }\n        }\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StraightRunRepair.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  - tests/sequence_grid2_01_samples.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StraightRunRepair.hpp
layout: document
title: "\u6A2A\u30FB\u7E26\u306E\u9577\u3055 K \u306E\u9023\u7D9A\u533A\u9593\u3092\
  \u5168\u6307\u5B9A\u5024\u306B\u3059\u308B\u6700\u5C0F\u70B9\u5909\u66F4\u6570"
---

良品 o、補修可能 .、補修不能 x からなる盤で、横または縦に連続した K マスをすべて良品にする最少補修数と位置を求める。

## API

`straight_run_repair(g,k)` は `optional<RunRepair>`。`begin` は列の開始座標、`vertical` は縦なら真。$K>0$。複数解では一つを返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightRunRepair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=straight_run_repair({"x.o","ooo"},3);
    assert(p && p->repairs==0 && !p->vertical);
}
~~~
{% endraw %}

## 正当性

各候補はちょうど K マスの横または縦の窓。補修不能なマスが含まれなければ必要十分な変更数は点の個数で、両方をスライドしながら更新すれば各候補を一度ずつ調べられる。

## 計算量・制約

時間 $O(HW)$、出力以外の領域 $O(1)$（幅0は形状検査 $O(H)$）。
