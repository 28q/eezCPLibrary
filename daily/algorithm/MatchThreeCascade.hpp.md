---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatchThreeCascade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchThreeCascade.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchThreeCascade.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MatchThreeCascade.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ CascadeResult {\n    Matrix stable;\n    std::vector<std::vector<Cell>> removed;\n\
    };\n// Mark all horizontal/vertical same-color runs of length >=3, erase together,\
    \ then let gravity act.\ninline CascadeResult match_three_cascade(Matrix a) {\n\
    \    auto [h, w] = detail::shape(a);\n    for (auto const &row : a)\n        for\
    \ (auto c : row)\n            if (c < 0)\n                throw std::invalid_argument(\"\
    negative candy\");\n    CascadeResult out;\n    for (;;) {\n        std::vector<bool>\
    \ hit(h * w);\n        for (int i = 0; i < h; ++i)\n            for (int j = 0;\
    \ j < w;) {\n                int l = j++;\n                while (j < w && a[i][j]\
    \ == a[i][l])\n                    ++j;\n                if (a[i][l] && j - l\
    \ >= 3)\n                    for (int x = l; x < j; ++x)\n                   \
    \     hit[i * w + x] = true;\n            }\n        for (int j = 0; j < w; ++j)\n\
    \            for (int i = 0; i < h;) {\n                int t = i++;\n       \
    \         while (i < h && a[i][j] == a[t][j])\n                    ++i;\n    \
    \            if (a[t][j] && i - t >= 3)\n                    for (int x = t; x\
    \ < i; ++x)\n                        hit[x * w + j] = true;\n            }\n \
    \       std::vector<Cell> cells;\n        for (int i = 0; i < h; ++i)\n      \
    \      for (int j = 0; j < w; ++j)\n                if (hit[i * w + j]) {\n  \
    \                  a[i][j] = 0;\n                    cells.push_back({i, j});\n\
    \                }\n        if (cells.empty())\n            break;\n        out.removed.push_back(std::move(cells));\n\
    \        for (int j = 0; j < w; ++j) {\n            int t = h;\n            for\
    \ (int i = h - 1; i >= 0; --i)\n                if (a[i][j])\n               \
    \     a[--t][j] = a[i][j];\n            while (t)\n                a[--t][j] =\
    \ 0;\n        }\n    }\n    out.stable = std::move(a);\n    return out;\n}\n}\
    \ // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MatchThreeCascade.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatchThreeCascade.hpp
layout: document
title: "\u7E26\u6A2A\u306E\u9577\u30553\u4EE5\u4E0A\u306E\u540C\u5024\u9023\u7D9A\u533A\
  \u9593\u6D88\u53BB\u3068\u5217\u5727\u7E2E\u306E\u53CD\u5FA9"
---

空セル $0$ と正の色番号からなる盤面について、縦または横に三個以上連続する同色をすべて同時に消し、各列を下詰めする操作を、消去がなくなるまで繰り返す。

## API

`match_three_cascade(a)`（名前空間 `eez::daily::board`）

`CascadeResult` の `stable` が最終盤面。`removed` は各ラウンドの**その時点での座標**。空セルは連の対象外。初期盤面では消去判定の前に重力を適用しない。補充・交換は行わない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchThreeCascade.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=match_three_cascade({{1,1,1},{2,3,4}});
    assert(p.removed.size()==1 && p.stable[0][0]==0);
}
~~~
{% endraw %}

## 判定の根拠

縦と横の最大同色連をすべて調べ、長さ三以上の連の和集合に印を付けてから消す。この順により交点セルが重複しない。各列を下から安定に圧縮することで重力後も上下の相対順が保存される。毎回少なくとも三セルが消えるため停止する。

## 計算量と契約

消去ラウンド数 $R$ に対して時間 $O((R+1)HW)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
