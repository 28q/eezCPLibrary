---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_03.cpp
    title: tests/sequence_grid_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RookRoundDecomposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookRoundDecomposition.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookRoundDecomposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RookRoundDecomposition.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\nstruct RookRun{std::int32_t repeat;std::vector<int>\
    \ column;};\nstruct RookRoundPlan{std::int64_t rounds;std::vector<RookRun> runs;};\n\
    // Add one to one cell per row and column in each round. Compress equal consecutive\
    \ rounds.\ninline std::optional<RookRoundPlan> rook_round_decomposition(const\
    \ Matrix& target){\n    auto [h,n]=detail::shape(target);if(h!=n)return {};\n\
    \    if(!n)return RookRoundPlan{0,{}};\n    Matrix left=target;std::vector<std::int64_t>\
    \ row(n),col(n);\n    for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(left[i][j]<0)throw\
    \ std::invalid_argument(\"negative stock\");row[i]+=left[i][j];col[j]+=left[i][j];}\n\
    \    const auto rounds=row[0];for(int i=0;i<n;++i)if(row[i]!=rounds||col[i]!=rounds)return\
    \ {};\n    RookRoundPlan out{rounds,{}};std::int64_t rem=rounds;\n    while(rem){std::vector<std::pair<int,int>>\
    \ e;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(left[i][j])e.emplace_back(i,j);\n\
    \        auto m=eez::daily::bipartite_matching(n,n,e);if(m.edge_ids.size()!=static_cast<std::size_t>(n))throw\
    \ std::logic_error(\"regular support lost matching\");\n        RookRun run{INT32_MAX,std::vector<int>(n)};for(auto\
    \ k:m.edge_ids){auto [i,j]=e[k];run.column[i]=j;run.repeat=std::min(run.repeat,left[i][j]);}\n\
    \        for(int i=0;i<n;++i)left[i][run.column[i]]-=run.repeat;\n        rem-=run.repeat;out.runs.push_back(std::move(run));}\n\
    \    return out;\n}\n}\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/RookRoundDecomposition.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RookRoundDecomposition.hpp
layout: document
title: "\u5404\u884C\u30FB\u5217\u306B\u4E00\u500B\u305A\u3064\u7F6E\u304F\u64CD\u4F5C\
  \u306B\u5206\u89E3\u3059\u308B"
---

非負整数の正方行列に対し、一手で各行・各列にちょうど一個ずつ駒を置いて、各セルの個数を指定どおりにできるかを判定する。

## API

`rook_round_decomposition(target)`（名前空間 `eez::daily::board`）

`optional<RookRoundPlan>` の `rounds` が必要な手数。各 `runs` の `repeat` 回、行 `i` の `column[i]` 列に一個ずつ置く。非正方なら `nullopt`、負数は `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookRoundDecomposition.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=rook_round_decomposition({{2,1},{1,2}});
    assert(p && p->rounds==3 && p->runs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

全行・全列の和が同じであることが必要。共通和を $K>0$ とすると、$s$ 行分の駒 $sK$ 個を収めるには少なくとも $s$ 列の正のセルと接続しなければならない。Hall の定理で正のセルに完全マッチングがある。選んだセルの最小残量をまとめて差し引くと、行和・列和の一致を保ちながら正のセルが一つ以上減る。

## 計算量と契約

$N$ 次、初期の正のセル数 $E$、出力バッチ数 $R\le E$。時間 $O(R(N^2+E\sqrt N)+N^2)$、出力を除く空間 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
