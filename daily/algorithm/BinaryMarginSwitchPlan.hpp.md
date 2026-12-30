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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryMarginSwitchPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryMarginSwitchPlan.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryMarginSwitchPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryMarginSwitchPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <numeric>\nnamespace eez::daily::board\
    \ {\nstruct MarginSwitch{int r,s,c,d;}; // rows r,s and columns c,d, diagonally\
    \ opposite bits equal\n// Only checkerboards 10/01 <-> 01/10 are legal; margins\
    \ stay fixed.\ninline std::optional<std::vector<MarginSwitch>> binary_margin_switch_plan(const\
    \ Bits& p,const Bits& q){\n    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return\
    \ {};\n    std::vector<int> col(w),check(w);\n    for(int i=0;i<h;++i){int a=0,b=0;for(int\
    \ j=0;j<w;++j){a+=p[i][j]-'0';b+=q[i][j]-'0';col[j]+=p[i][j]-'0';check[j]+=q[i][j]-'0';}if(a!=b)return\
    \ {};}\n    if(col!=check)return {};\n    auto canonical=[&](Bits x){\n      \
    \  auto remain=col;std::vector<int> perm(w);std::iota(perm.begin(),perm.end(),0);std::vector<MarginSwitch>\
    \ out;\n        for(int i=0;i<h;++i){\n            std::sort(perm.begin(),perm.end(),[&](int\
    \ a,int b){return remain[a]!=remain[b]?remain[a]>remain[b]:a<b;});\n         \
    \   int k=static_cast<int>(std::count(x[i].begin(),x[i].end(),'1'));std::vector<int>\
    \ need,extra;\n            for(int z=0;z<w;++z){int j=perm[z];if(z<k&&x[i][j]=='0')need.push_back(j);if(z>=k&&x[i][j]=='1')extra.push_back(j);}\n\
    \            for(std::size_t z=0;z<need.size();++z){\n                int c=need[z],d=extra[z],s=i+1;while(s<h&&(x[s][c]!='1'||x[s][d]!='0'))++s;\n\
    \                if(s==h)throw std::logic_error(\"missing margin donor\");\n \
    \               out.push_back({i,s,c,d});std::swap(x[i][c],x[i][d]);std::swap(x[s][c],x[s][d]);}\n\
    \            for(int j=0;j<w;++j)remain[j]-=x[i][j]-'0';\n        }\n        return\
    \ out;\n    };\n    auto a=canonical(p),b=canonical(q);a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinaryMarginSwitchPlan.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryMarginSwitchPlan.hpp
layout: document
title: "\u4E8C\u5024\u884C\u5217\u306E\u884C\u548C\u30FB\u5217\u548C\u3092\u4FDD\u3064\
  2\u884C2\u5217\u306E4\u30BB\u30EB\u53CD\u8EE2\u306B\u3088\u308B\u5909\u63DB"
---

二値行列 $P,Q$ に対し、任意の異なる二行と二列の交点の2×2小行列で、対角の値は等しく隣接値は異なる場合だけ四セルを同時反転できる。$P$ を $Q$ に変換できるかを判定し、操作列を求める。

## API

`binary_margin_switch_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<MarginSwitch>>` の `{r,s,c,d}` は選ぶ二行二列。不能なら `nullopt`。行和・列和を厳密に保存する合法手のみで、手数は最小とは限らない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryMarginSwitchPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=binary_margin_switch_plan({"10","01"},{"01","10"});
    assert(p && p->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

各行の和・各列の和の一致が必要。両者を同じ標準形へ移す。上から順に、その行の $1$ の数だけ残りの列和が大きい列を選ぶ（同点は添字順）。欲しい列 $c$ に $0$、余った列 $d$ に $1$ があれば、残り列和は $c\ge d$ なので下方に $c=1,d=0$ の行が必ずある。そこで交換してこの行を確定する。二つの標準化の片方を逆順にたどれば十分性と構成が得られる。

## 計算量と契約

時間 $O(HW(H+\log W))$（幅一以下は比較不要）、空間 $O(HW)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
