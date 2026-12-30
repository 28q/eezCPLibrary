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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousLineErosion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousLineErosion.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousLineErosion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousLineErosion.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ ErosionRound{std::vector<int> rows,columns;};\nstruct ErosionResult{std::vector<ErosionRound>\
    \ rounds;std::vector<int> rows,columns;};\n// In each synchronous round erase\
    \ every monochrome surviving line of current length >=2.\ninline ErosionResult\
    \ simultaneous_line_erosion(const Matrix& p){\n    auto [h,w]=detail::shape(p);using\
    \ Hist=std::map<std::int32_t,int>;\n    std::vector<Hist> rh(h),ch(w);for(int\
    \ i=0;i<h;++i)for(int j=0;j<w;++j){++rh[i][p[i][j]];++ch[j][p[i][j]];}\n    std::vector<bool>\
    \ gone_r(h),gone_c(w);ErosionRound cur;int alive_h=h,alive_w=w;\n    for(int i=0;i<h;++i)if(w>=2&&rh[i].size()==1)cur.rows.push_back(i);\n\
    \    for(int j=0;j<w;++j)if(h>=2&&ch[j].size()==1)cur.columns.push_back(j);\n\
    \    ErosionResult out;\n    while(!cur.rows.empty()||!cur.columns.empty()){\n\
    \        for(auto i:cur.rows)gone_r[i]=true;\n        for(auto j:cur.columns)gone_c[j]=true;\n\
    \        alive_h-=static_cast<int>(cur.rows.size());alive_w-=static_cast<int>(cur.columns.size());\n\
    \        ErosionRound next;\n        auto drop=[](Hist& m,std::int32_t x){auto\
    \ it=m.find(x);if(!--it->second){m.erase(it);return m.size()==1;}return false;};\n\
    \        for(auto i:cur.rows)for(int j=0;j<w;++j)if(!gone_c[j]&&drop(ch[j],p[i][j])&&alive_h>=2)next.columns.push_back(j);\n\
    \        for(auto j:cur.columns)for(int i=0;i<h;++i)if(!gone_r[i]&&drop(rh[i],p[i][j])&&alive_w>=2)next.rows.push_back(i);\n\
    \        out.rounds.push_back(std::move(cur));cur=std::move(next);\n    }\n  \
    \  for(int i=0;i<h;++i)if(!gone_r[i])out.rows.push_back(i);\n    for(int j=0;j<w;++j)if(!gone_c[j])out.columns.push_back(j);\n\
    \    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SimultaneousLineErosion.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SimultaneousLineErosion.hpp
layout: document
title: "\u5358\u8272\u306B\u306A\u3063\u305F\u884C\u30FB\u5217\u3092\u540C\u6642\u306B\
  \u6D88\u3059\u904E\u7A0B"
---

整数ラベル行列に対し、残存セルが二個以上で全て同じ値である行・列を同時に削除する。この操作を削除対象がなくなるまで繰り返す。 反復ごとの削除行・削除列と残存行・列の添字を返す。

## API

`simultaneous_line_erosion(p)`（名前空間 `eez::daily::board`）

`ErosionResult` の `rounds` はラウンド別の元の行・列番号。`rows,columns` は最後に残る元の添字（昇順）。逐次削除ではなく、消去条件の判定はラウンド開始時の盤面で行う。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousLineErosion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=simultaneous_line_erosion({{1,1},{1,2}});
    assert(p.rounds.size()==1 && p.rows[0]==1 && p.columns[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各線に残る色の個数を管理する。同一ラウンドで消える線をまず確定し、残る線だけの頻度を減らす。二種類以上から一種類に変わった線は次ラウンドの候補になる。ただし残存長が二以上のときに限る。色の種類は減るだけなので同じ線を何度も予約しない。

## 計算量と契約

$L=\max(H,W)$ として $L\ge2$ なら時間 $O(HW\log L)$、空間 $O(HW+H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
