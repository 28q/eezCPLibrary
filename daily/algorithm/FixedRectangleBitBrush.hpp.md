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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRectangleBitBrush.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRectangleBitBrush.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRectangleBitBrush.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRectangleBitBrush.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Toggle every cell in a fixed a-by-b rectangle, without wrapping.\ninline std::optional<std::vector<Cell>>\
    \ fixed_rectangle_bit_brush(const Bits& p,const Bits& q,int a,int b){\n    detail::positive(a,b);\
    \ auto [h,w]=detail::bits(p); if(detail::bits(q)!=detail::Shape{h,w}) return {};\n\
    \    std::vector<Cell> out; std::vector<std::vector<char>> d(h,std::vector<char>(w));\
    \ std::vector<char> col(w);\n    for(int i=0;i<h;++i){\n        char cur=0;\n\
    \        for(int j=0;j<w;++j){\n            col[j]^=d[i][j]; cur^=col[j];\n  \
    \          if((p[i][j]!=q[i][j])==bool(cur)) continue;\n            if(a>h-i||b>w-j)\
    \ return {};\n            out.push_back({i,j});cur^=1;col[j]^=1;\n           \
    \ if(j<w-b) d[i][j+b]^=1;\n            if(i<h-a){d[i+a][j]^=1;if(j<w-b)d[i+a][j+b]^=1;}\n\
    \        }\n    }\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedRectangleBitBrush.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedRectangleBitBrush.hpp
layout: document
title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u306E\u9577\u65B9\u5F62\u3092\u53CD\u8EE2\u3059\
  \u308B"
---

二値盤面 $P,Q$ と正整数 $a,b$ に対し、盤内の $a\times b$ 長方形の全マスを同時に反転して $P$ を $Q$ にする最小手数と操作列を求める。上下左右はつながらない。

## API

`fixed_rectangle_bit_brush(p,q,a,b)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。各 `{r,c}` は反転長方形の左上。長さが最小手数。盤面の形が不一致または到達不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FixedRectangleBitBrush.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = fixed_rectangle_bit_brush({"000","000"},{"011","011"},2,2);
    assert(plan && plan->size()==1 && plan->front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

左上から走査すると、まだ決めていない長方形のうち現在マスを変更できるのは、このマスを左上とするものだけである。反転が必要なら一度使い、はみ出すなら不可能。二回の使用は消せるため、求まった奇数回使用の集合が最短。二次元差分で使用中の長方形の偶奇を追う。

## 計算量と契約

時間 $O(HW)$、空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
