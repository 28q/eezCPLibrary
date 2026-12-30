---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColorClusterGravityChains.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorClusterGravityChains.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColorClusterGravityChains.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorClusterGravityChains.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorClusterGravityChains.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, Bits> color_cluster_gravity_chains(Bits a, int threshold\
    \ = 4) {\n  auto [h, w] = detail::shape(a);\n  if (threshold <= 0) {\n    throw\
    \ std::invalid_argument(\"threshold\");\n  }\n  int n = h * w, rounds = 0;\n \
    \ while (true) {\n    std::vector<unsigned char> seen(n);\n    std::vector<int>\
    \ erase, q;\n    for (int i = 0; i < n; ++i) {\n      if (a[i / w][i % w] != '.'\
    \ && !seen[i]) {\n        seen[i] = 1;\n        q.assign(1, i);\n        char\
    \ x = a[i / w][i % w];\n        for (std::size_t j = 0; j < q.size(); ++j) {\n\
    \          int v = q[j];\n          for (int k = 0; k < 4; ++k) {\n          \
    \  int r = v / w + detail::dr[k], c = v % w + detail::dc[k];\n            if (r\
    \ >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && a[r][c] == x) {\n  \
    \            seen[r * w + c] = 1;\n              q.push_back(r * w + c);\n   \
    \         }\n          }\n        }\n        if (static_cast<int>(q.size()) >=\
    \ threshold) {\n          erase.insert(erase.end(), q.begin(), q.end());\n   \
    \     }\n      }\n    }\n    if (erase.empty()) {\n      break;\n    }\n    ++rounds;\n\
    \    for (int j : erase) {\n      a[j / w][j % w] = '.';\n    }\n    for (int\
    \ c = 0; c < w; ++c) {\n      int p = h;\n      for (int r = h - 1; r >= 0; --r)\
    \ {\n        if (a[r][c] != '.') {\n          a[--p][c] = a[r][c];\n        }\n\
    \      }\n      while (p > 0) {\n        a[--p][c] = '.';\n      }\n    }\n  }\n\
    \  return {rounds, std::move(a)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColorClusterGravityChains.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColorClusterGravityChains.hpp
layout: document
title: "\u540C\u5024\u56DB\u9023\u7D50\u6210\u5206\u306E\u30B5\u30A4\u30BA\u95BE\u5024\
  \u4ED8\u304D\u540C\u6642\u524A\u9664\u30FB\u5217\u5727\u7E2E"
---

色と空白からなる盤で、指定個数以上の同色四連結成分を全て同時に消し、各列を落下させる。消去を伴う回数および静止盤を求める。

## API

`color_cluster_gravity_chains(board, threshold)` は `{rounds, board}`。空白は .。初期に空きがあっても最初の判定前には落下させない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorClusterGravityChains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [n,b]=color_cluster_gravity_chains({"A.","AA"},3); assert(n==1 && b[1]=="..");
}
~~~
{% endraw %}

## 正当性

各回の成分判定を同じ盤で行い、全ての除去を確定した後に列順を保って下詰めする。これは同時消去と落下の規則そのもので、消去がなければ固定点である。

## 計算量・制約

連鎖回数 $R$、盤面積 $S$ とすると時間 $O((R+1)S)$、空間 $O(S)$。
