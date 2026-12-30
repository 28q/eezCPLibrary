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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrossLightsOutPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossLightsOutPlan.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossLightsOutPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CrossLightsOutPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nenum\
    \ class LightsVerdict { solved, impossible, width_limit };\nstruct LightsPlan\
    \ {LightsVerdict verdict; std::vector<Cell> presses;};\n// Standard plus (self\
    \ and in-bounds orthogonal neighbours), no wrap or blocked cells.\ninline LightsPlan\
    \ cross_lights_out(const Bits& p,const Bits& q,int width_limit=18){\n    if(width_limit<0||width_limit>24)throw\
    \ std::invalid_argument(\"width_limit outside [0,24]\");\n    auto [H,W]=detail::bits(p);if(detail::bits(q)!=detail::Shape{H,W})return\
    \ {LightsVerdict::impossible,{}};\n    if(p==q)return {LightsVerdict::solved,{}};\n\
    \    bool tr=W>H;int w=std::min(W,H),h=std::max(W,H);\n    if(w>width_limit)return\
    \ {LightsVerdict::width_limit,{}};\n    using U=std::uint32_t; const U end=U(1)<<w,\
    \ mask=end-1;\n    std::vector<U> d(h);for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto\
    \ [r,c]=tr?Cell{j,i}:Cell{i,j};d[i]|=U(p[r][c]!=q[r][c])<<j;}\n    auto next=[&](int\
    \ i,U a,U b){return (d[i]^a^b^(b<<1)^(b>>1))&mask;};\n    int best=std::numeric_limits<int>::max();U\
    \ first=0;\n    for(U s=0;s<end;++s){U a=0,b=s;int cost=0;for(int i=0;i<h;++i){cost+=std::popcount(b);U\
    \ v=next(i,a,b);a=b;b=v;}if(!b&&cost<best){best=cost;first=s;}}\n    if(best==std::numeric_limits<int>::max())return\
    \ {LightsVerdict::impossible,{}};\n    LightsPlan out{LightsVerdict::solved,{}};U\
    \ a=0,b=first;\n    for(int i=0;i<h;++i){for(int j=0;j<w;++j)if((b>>j)&1)out.presses.push_back(tr?Cell{j,i}:Cell{i,j});U\
    \ v=next(i,a,b);a=b;b=v;}\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrossLightsOutPlan.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrossLightsOutPlan.hpp
layout: document
title: "\u5341\u5B57\u8FD1\u508D\u306E\u540C\u6642 XOR \u306B\u3088\u308B\u4E8C\u5024\
  \u884C\u5217\u5909\u63DB\u306E\u6700\u5C11\u56DE\u6570"
---

二値盤面 $P,Q$ に対し、押したマスと上下左右の盤内の隣を反転して $P$ を $Q$ にする最小押下列を求める。壁・周回なし。

## API

`cross_lights_out(p,q,width_limit=18)`（名前空間 `eez::daily::board`）

`LightsPlan{verdict,presses}`。`solved` は最短解、`impossible` は解なし、`width_limit` は未判定。`width_limit` は $0$ 以上 $24$ 以下。形不一致は `impossible`、一致済みなら上限によらず空の最短解。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossLightsOutPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = cross_lights_out({"00","00"},{"11","10"});
    assert(plan.verdict==LightsVerdict::solved && plan.presses.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

短辺が幅になるよう必要なら転置する。どのセルも二度押す必要はない。最初の行の押し方を決めると、前の行を正すには次の行で同じ列を押す以外になく、最後まで一意。最終行も一致した候補のうち、押した個数が最小のものを返す。

## 計算量と契約

$S=\min(H,W), L=\max(H,W)$。計算対象なら時間 $O(HW+L2^S)$、出力を除く空間 $O(L)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
