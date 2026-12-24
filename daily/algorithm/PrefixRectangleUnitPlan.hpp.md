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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRectangleUnitPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRectangleUnitPlan.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRectangleUnitPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRectangleUnitPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ PrefixRectangleRun{int bottom,right;std::int64_t signed_count;}; // endpoints\
    \ EXCLUSIVE\nstruct PrefixRectanglePlan{std::uint64_t moves;std::vector<PrefixRectangleRun>\
    \ runs;};\n// Add +1 or -1 to a top-left prefix rectangle. Values during replay\
    \ are mathematical integers.\ninline std::optional<PrefixRectanglePlan> prefix_rectangle_unit_plan(const\
    \ Matrix& p,const Matrix& q){\n    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return\
    \ {};\n    auto d=[&](int i,int j)->std::int64_t{return i<h&&j<w?std::int64_t(q[i][j])-p[i][j]:0;};\n\
    \    PrefixRectanglePlan out{0,{}};\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto\
    \ x=d(i,j)-d(i+1,j)-d(i,j+1)+d(i+1,j+1);if(!x)continue;\n        auto v=static_cast<std::uint64_t>(x<0?-x:x);\n\
    \        if(v>std::numeric_limits<std::uint64_t>::max()-out.moves)throw std::overflow_error(\"\
    minimum move count\");\n        out.moves+=v;out.runs.push_back({i+1,j+1,x});}\n\
    \    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixRectangleUnitPlan.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixRectangleUnitPlan.hpp
layout: document
title: "\u5DE6\u4E0A\u306B\u56FA\u5B9A\u3057\u305F\u9577\u65B9\u5F62\u3078\u306E\u5358\
  \u4F4D\u52A0\u6E1B\u7B97"
---

符号付き 32 bit 整数の盤面 $P,Q$ に対し、左上を原点とする任意の非空長方形の全セルに $+1$ または $-1$ を加え、$P$ を $Q$ にする最小回数を求める。途中のセル値は数学的な整数として扱う。

## API

`prefix_rectangle_unit_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<PrefixRectanglePlan>`。`moves` は最小手数、`runs` の `{bottom,right,signed_count}` は半開領域 $[0,bottom)\times[0,right)$ と正味の回数。形不一致は `nullopt`。真の手数が `uint64_t` に収まらない場合は `overflow_error`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrefixRectangleUnitPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v = prefix_rectangle_unit_plan({{0,0},{0,0}},{{2,1},{1,1}});
    assert(v && v->moves==2);
}
~~~
{% endraw %}

## 判定の根拠

$D=Q-P$ とし、盤外は $0$ とする。各左上長方形の正味回数は右下からの二次元差分 $D_{i,j}-D_{i+1,j}-D_{i,j+1}+D_{i+1,j+1}$ に一意に決まる。その絶対値合計は下界であり、各長方形に必要な符号の操作だけを行えば達成される。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
