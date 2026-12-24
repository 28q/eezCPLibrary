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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareOverwriteRecovery.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareOverwriteRecovery.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareOverwriteRecovery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SquareOverwriteRecovery.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ SquareStroke {int r,c;std::int32_t color;};\n// From zero, repaint any 2x2 square\
    \ with a positive literal; zero is not paintable.\ninline std::optional<std::vector<SquareStroke>>\
    \ square_overwrite_recovery(const Matrix& q){\n    auto [h,w]=detail::shape(q);\
    \ Matrix left=q;\n    for(auto const& row:q)for(auto c:row)if(c<0)throw std::invalid_argument(\"\
    negative paint\");\n    std::vector<SquareStroke> out; std::queue<Cell> todo;\n\
    \    auto offer=[&](int i,int j){if(i>=0&&j>=0&&i<h-1&&j<w-1) todo.push({i,j});};\n\
    \    for(int i=0;i<h-1;++i)for(int j=0;j<w-1;++j)offer(i,j);\n    while(!todo.empty()){\n\
    \        auto [i,j]=todo.front();todo.pop();std::int32_t c=-1;bool ok=true;\n\
    \        for(int r=i;r<=i+1;++r)for(int s=j;s<=j+1;++s){auto v=left[r][s];if(v==0||(v>0&&c>0&&c!=v))ok=false;if(v>0)c=v;}\n\
    \        if(!ok||c<0)continue;\n        out.push_back({i,j,c});for(int r=i;r<=i+1;++r)for(int\
    \ s=j;s<=j+1;++s)left[r][s]=-1;\n        for(int r=i-1;r<=i+1;++r)for(int s=j-1;s<=j+1;++s)offer(r,s);\n\
    \    }\n    for(auto const& row:left)for(auto v:row)if(v>0)return {};\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareOverwriteRecovery.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareOverwriteRecovery.hpp
layout: document
title: "2\xD72 \u306E\u91CD\u306D\u5857\u308A\u3092\u9006\u9806\u306B\u5FA9\u5143\u3059\
  \u308B"
---

空白盤面から $2\times2$ の正方形を正の単色で何度でも上書きする。非負整数の目標盤面 $Q$ を作る操作列を求める。$0$ は一度も塗れない空白。

## API

`square_overwrite_recovery(q)`（名前空間 `eez::daily::board`）

`optional<vector<SquareStroke>>`。`{r,c,color}` は左上と塗る色。不能なら `nullopt`。最短とは限らない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareOverwriteRecovery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = square_overwrite_recovery({{1,2,2},{1,2,2}});
    assert(plan && plan->size()==2 && plan->back().color==2);
}
~~~
{% endraw %}

## 判定の根拠

逆向きに、未処理セルがすべて同じ正の色で空白を含まない正方形を消す。解がある場合、最後の有効な一手はこの条件を満たす。他の候補を先に消しても未処理セルが減るだけなので解を失わない。消去位置の周囲だけを再評価し、未処理の正のセルが残るか調べる。

## 計算量と契約

各消去で一つ以上のセルが消え、候補の再評価は定数個。時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[Codeforces 1638D: Big Brush](https://codeforces.com/contest/1638/problem/D)。
