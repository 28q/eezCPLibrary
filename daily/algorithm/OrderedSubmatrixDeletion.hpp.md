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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSubmatrixDeletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSubmatrixDeletion.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSubmatrixDeletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSubmatrixDeletion.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ SubmatrixEmbedding {std::vector<int> rows,columns;};\n// Delete whole rows and\
    \ columns, retaining the relative order on both axes.\ninline std::optional<SubmatrixEmbedding>\
    \ ordered_submatrix_deletion(const Matrix& p,const Matrix& q){\n    auto [h,w]=detail::shape(p);auto\
    \ [r,c]=detail::shape(q);if(r>h||c>w)return {};\n    auto comb=[](int n,int k){long\
    \ double v=1;for(int i=1;i<=std::min(k,n-k);++i)v*=static_cast<long double>(n-i+1)/i;return\
    \ v;};\n    bool tr=comb(w,c)<comb(h,r);if(tr){std::swap(h,w);std::swap(r,c);}\n\
    \    auto at=[&](const Matrix& a,int i,int j){return tr?a[j][i]:a[i][j];};\n \
    \   std::vector<int> s(r),columns;for(int i=0;i<r;++i)s[i]=i;\n    do{\n     \
    \   columns.clear();int next=0;for(int j=0;j<w&&next<c;++j){bool ok=true;for(int\
    \ i=0;i<r&&ok;++i)ok=at(p,s[i],j)==at(q,i,next);\n            if(ok){columns.push_back(j);++next;}}\n\
    \        if(next==c)return tr?SubmatrixEmbedding{columns,s}:SubmatrixEmbedding{s,columns};\n\
    \        int k=r-1;while(k>=0&&s[k]==h-r+k)--k;if(k<0)break;\n        ++s[k];for(int\
    \ i=k+1;i<r;++i)s[i]=s[i-1]+1;\n    }while(true);return {};\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedSubmatrixDeletion.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedSubmatrixDeletion.hpp
layout: document
title: "\u884C\u5217\u304B\u3089\u884C\u30FB\u5217\u3092\u6D88\u3057\u3066\u4E00\u81F4\
  \u3055\u305B\u308B"
---

整数行列 $P,Q$ に対し、行全体・列全体を任意の順で削除して $P$ を $Q$ にできるかを判定する。残る行・列の相対順は保存する。

## API

`ordered_submatrix_deletion(p,q)`（名前空間 `eez::daily::board`）

`optional<SubmatrixEmbedding>`。可能なら残す `rows` と `columns`（元盤面上の昇順の添字）、不可能なら `nullopt`。軸の一方の組合せを列挙するため、少なくとも一方の選択肢数が小さい場合用。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedSubmatrixDeletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v = ordered_submatrix_deletion({{1,2,3},{4,5,6}},{{4,6}});
    assert(v && v->rows[0]==1 && v->columns[1]==2);
}
~~~
{% endraw %}

## 判定の根拠

残る行の選び方を固定すると、列は選択済み行上の列ベクトルの部分列マッチになる。各列を左から貪欲に対応させても後の候補は失われない。行・列を入れ替えた探索も同じなので、列挙数を比較して方向を選ぶ。

## 計算量と契約

$P$ を $H\times W$、$Q$ を $R\times C$ とする。行列挙の場合 $O(\binom{H}{R}WR)$（$R,C,W>0$）、列列挙なら転置した式。形状チェックと軸選択で $O(H+W+R+C)$、追加空間 $O(R+C)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[AtCoder ABC264 C: Matrix Reducing](https://atcoder.jp/contests/abc264/tasks/abc264_c)。
