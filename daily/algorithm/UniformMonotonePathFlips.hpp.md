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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformMonotonePathFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformMonotonePathFlips.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformMonotonePathFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformMonotonePathFlips.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\nstruct UniformPathPlan{std::uint64_t cost;std::vector<int> rows,columns;std::vector<Cell>\
    \ path;};\n// Nonnegative 32-bit prices, minimum cost to make one right/down corner-to-corner\
    \ path uniform.\ninline std::optional<UniformPathPlan> uniform_monotone_path_flips(const\
    \ Bits& p,const std::vector<std::uint32_t>& row,const std::vector<std::uint32_t>&\
    \ col){\n    auto [h,w]=detail::bits(p);\n    if(row.size()!=static_cast<std::size_t>(h)||col.size()!=static_cast<std::size_t>(w))throw\
    \ std::invalid_argument(\"price vector shape\");\n    if(!h||!w)return {};\n \
    \   using U=std::uint64_t;const U inf=std::numeric_limits<U>::max();\n    std::vector<std::array<U,4>>\
    \ d(h*w,{inf,inf,inf,inf});\n    std::vector<std::array<char,4>> par(h*w);\n \
    \   for(int a=0;a<2;++a)for(int b=0;b<2;++b)d[0][2*a+b]=U(a)*row[0]+U(b)*col[0];\n\
    \    for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(int s=0;s<4;++s){int k=i*w+j;auto\
    \ val=d[k][s];if(val==inf)continue;\n        if(i+1<h){int t=s^(2*(p[i][j]!=p[i+1][j]));U\
    \ v=val+U(t/2)*row[i+1];if(v<d[k+w][t]){d[k+w][t]=v;par[k+w][t]='D';}}\n     \
    \   if(j+1<w){int t=s^(p[i][j]!=p[i][j+1]);U v=val+U(t&1)*col[j+1];if(v<d[k+1][t]){d[k+1][t]=v;par[k+1][t]='R';}}\n\
    \    }\n    int s=static_cast<int>(std::min_element(d.back().begin(),d.back().end())-d.back().begin());UniformPathPlan\
    \ out{d.back()[s],{},{},{}};\n    for(int i=h-1,j=w-1;;){out.path.push_back({i,j});if(!i&&!j){if(s/2)out.rows.push_back(0);if(s&1)out.columns.push_back(0);break;}\n\
    \        if(par[i*w+j][s]=='D'){if(s/2)out.rows.push_back(i);s^=2*(p[i][j]!=p[i-1][j]);--i;}\n\
    \        else {if(s&1)out.columns.push_back(j);s^=(p[i][j]!=p[i][j-1]);--j;}}\n\
    \    std::reverse(out.path.begin(),out.path.end());return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformMonotonePathFlips.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformMonotonePathFlips.hpp
layout: document
title: "\u884C\u5217\u53CD\u8EE2\u3067\u5358\u8272\u306E\u53F3\u4E0B\u7D4C\u8DEF\u3092\
  \u6700\u5C0F\u8CBB\u7528\u3067\u4F5C\u308B"
---

二値盤面と行・列ごとの非負費用に対し、行全体または列全体を反転し、左上から右下まで右・下だけで進む単色経路を一本作る最小費用を求める。

## API

`uniform_monotone_path_flips(p,row,col)`（名前空間 `eez::daily::board`）

行・列の費用は `vector<uint32_t>`。`optional<UniformPathPlan>` の `cost`、`rows`、`columns`、`path` に最適解を返す。セルのない盤面は `nullopt`。経路の始点・終点も含む。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniformMonotonePathFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=uniform_monotone_path_flips({"01"},{100},{3,2});
    assert(s && s->cost==2 && s->columns[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

経路を右に進む際、その列を初めて訪れる。前のセルと色を合わせるため新しい列の反転有無は、現在列の反転有無と二セルの元の色から一意。下も同様。各セルで現在行・列の反転有無四状態の最小値を持てばよく、通り抜けた線に戻らないため二重課金しない。

## 計算量と契約

時間・空間 $O(HW)$。費用は `uint64_t`。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
