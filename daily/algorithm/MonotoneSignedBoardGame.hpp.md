---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_01_samples.cpp
    title: tests/sequence_grid2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSignedBoardGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSignedBoardGame.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneSignedBoardGame.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSignedBoardGame.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSignedBoardGame.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t monotone_signed_board_game(const Matrix& score){\n  \
    \  auto [h,w]=detail::shape(score);if(!h||!w)throw std::invalid_argument(\"empty\"\
    );\n    std::vector<std::int64_t> dp(w);\n    for(int r=h-1;r>=0;--r)for(int c=w-1;c>=0;--c){\n\
    \        if(r==h-1&&c==w-1)continue;\n        std::int64_t best=std::numeric_limits<std::int64_t>::min();\n\
    \        if(c+1<w)best=std::max(best,std::int64_t(score[r][c+1])-dp[c+1]);\n \
    \       if(r+1<h)best=std::max(best,std::int64_t(score[r+1][c])-dp[c]);\n    \
    \    dp[c]=best;\n    }\n    return dp[0];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneSignedBoardGame.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  - tests/sequence_grid2_01_samples.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneSignedBoardGame.hpp
layout: document
title: "\u4EA4\u4E92\u306B\u53F3\u4E0B\u3078\u52D5\u304B\u3059\u5F97\u70B9\u30B2\u30FC\
  \u30E0\u306E\u6700\u9069\u306A\u70B9\u5DEE"
---

整数の得点がある格子の左上から2人が交互に右または下へ駒を1歩動かし、移動先の得点を自分に加える。両者が最適なときの先手得点−後手得点を求める。

## API

`monotone_signed_board_game(score)`。非空長方形の `Matrix`。左上自体の得点は加えない。終了は右下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSignedBoardGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_signed_board_game({{1,-1},{1,-1}})==2);
}
~~~
{% endraw %}

## 正当性

手番プレイヤーから見た差では、移動して得る点から次の状態での相手の最適差を引く。終端の0から右と下を比較して大きい方を選ぶ後退DPで、最適な相手にも達成できる値が決まる。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。得点は符号付き32ビットで、経路上の合計は符号付き64ビットに収まる。
