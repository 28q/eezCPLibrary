---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_03.cpp
    title: tests/sequence_grid2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_03_samples.cpp
    title: tests/sequence_grid2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TorusRayMaximumWord.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TorusRayMaximumWord.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TorusRayMaximumWord.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TorusRayMaximumWord.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TorusRayMaximumWord.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TorusRayWord{std::string digits;Cell start,step;};\ninline TorusRayWord\
    \ torus_ray_maximum_word(const Bits& g){\n    auto [n,w]=detail::shape(g);if(!n||n!=w)throw\
    \ std::invalid_argument(\"not square\");\n    for(const auto& row:g)for(char c:row)if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"digit\");\n    TorusRayWord best{};std::string cur(n,'0');\n\
    \    auto wrap=[n](int x){return x<0?n-1:x==n?0:x;};\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)for(int dr=-1;dr<=1;++dr)for(int dc=-1;dc<=1;++dc)if(dr||dc){\n\
    \        int r=i,c=j;for(int k=0;k<n;++k){cur[k]=g[r][c];r=wrap(r+dr);c=wrap(c+dc);}\n\
    \        if(cur>best.digits)best={cur,{i,j},{dr,dc}};\n    }\n    return best;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TorusRayMaximumWord.hpp
  requiredBy:
  - tests/sequence_grid2_03_samples.cpp
  - tests/sequence_grid2_03.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TorusRayMaximumWord.hpp
layout: document
title: "\u30C8\u30FC\u30E9\u30B9\u76E4\u3092\u516B\u65B9\u5411\u306B\u76F4\u9032\u3057\
  \u3066\u6700\u5927\u306E\u6570\u5217\u3092\u8AAD\u3080"
---

正方形の数字盤から開始セルと八近傍方向を一つ選び、端をまたいで辺長ぶんの数字を読む。得られる最大の数字列と読み始めの座標・方向を求める。

## API

`torus_ray_maximum_word(g)` 。正方形非空で数字0〜9。整数に変換せず `TorusRayWord{digits,start,step}` を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TorusRayMaximumWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(torus_ray_maximum_word({"18","24"}).digits=="84");
}
~~~
{% endraw %}

## 正当性

開始点と方向の全組で長さが等しい。したがって数値の大小は桁列の辞書順と一致し、各候補を桁溢れなしに比較できる。

## 計算量・制約

辺長 $N$ に対し時間 $O(N^3)$、領域 $O(N)$。
