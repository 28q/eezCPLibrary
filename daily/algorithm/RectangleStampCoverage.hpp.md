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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleStampCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleStampCoverage.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleStampCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleStampCoverage.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Paint 1 over any all-target-1 a-by-b rectangle. Overlap is permitted, never\
    \ erase.\ninline std::optional<std::vector<Cell>> rectangle_stamp_coverage(const\
    \ Bits& p,const Bits& q,int a,int b){\n    detail::positive(a,b);auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return\
    \ {};\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]=='1'&&q[i][j]=='0')return\
    \ {};\n    if(p==q)return std::vector<Cell>{};\n    if(a>h||b>w)return {};\n \
    \   using T=std::int64_t;using G=std::vector<std::vector<T>>;\n    auto get=[](const\
    \ G& v,int i,int j)->T{return i<0||j<0?0:v[i][j];};\n    auto sum=[&](const G&\
    \ v,int t,int l,int i,int j){return v[i][j]-get(v,t-1,j)-get(v,i,l-1)+get(v,t-1,l-1);};\n\
    \    G zero(h,std::vector<T>(w)),valid=zero;std::vector<Cell> out;\n    for(int\
    \ i=0;i<h;++i){T z=0;for(int j=0;j<w;++j){z+=q[i][j]=='0';zero[i][j]=z+get(zero,i-1,j);}}\n\
    \    for(int i=0;i<h;++i){T z=0;for(int j=0;j<w;++j){\n        if(a<=h-i&&b<=w-j&&!sum(zero,i,j,i+a-1,j+b-1)){out.push_back({i,j});++z;}\n\
    \        valid[i][j]=z+get(valid,i-1,j);\n        if(p[i][j]!=q[i][j]&&!sum(valid,std::max(0,i-a+1),std::max(0,j-b+1),i,j))return\
    \ {};\n    }}\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangleStampCoverage.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangleStampCoverage.hpp
layout: document
title: "\u540C\u3058\u9577\u65B9\u5F62\u30B9\u30BF\u30F3\u30D7\u3067\u4E8C\u5024\u76E4\
  \u9762\u3092\u57CB\u3081\u308B"
---

二値盤面 $P,Q$ と正整数 $a,b$ に対し、盤内の $a\times b$ 長方形に $1$ を上書きして $P$ を $Q$ にできるかを判定する。重なりは許すが、消去・回転はしない。

## API

`rectangle_stamp_coverage(p,q,a,b)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。可能なら押す左上座標、不能なら `nullopt`。操作列は最小とは限らず、既に一致なら空。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleStampCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p = rectangle_stamp_coverage({"100","000"},{"111","011"},2,2);
    assert(p && p->size()==1 && p->front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

$P$ の $1$ が $Q$ の $0$ になることはない。$Q$ の $1$ のみに重なる合法スタンプをすべて使っても悪化しないため、必要な各セルが少なくとも一枚で覆われることが必要十分。目標の空白数、合法な左上位置数の二次元累積和を使う。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
