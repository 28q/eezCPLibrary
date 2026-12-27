---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OverwritingRookStream.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverwritingRookStream.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OverwritingRookStream.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OverwritingRookStream.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverwritingRookStream.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<std::vector<int>, std::vector<Cell>>\noverwriting_rook_stream(int\
    \ h, int w, const std::vector<Cell> &p) {\n  if (h < 0 || w < 0) {\n    throw\
    \ std::invalid_argument(\"size\");\n  }\n  std::map<int, int> row, col;\n  std::vector<int>\
    \ counts;\n  counts.reserve(p.size());\n  for (auto [r, c] : p) {\n    if (r <\
    \ 0 || r >= h || c < 0 || c >= w) {\n      throw std::invalid_argument(\"position\"\
    );\n    }\n    if (auto t = row.find(r); t != row.end()) {\n      col.erase(t->second);\n\
    \      row.erase(t);\n    }\n    if (auto t = col.find(c); t != col.end()) {\n\
    \      row.erase(t->second);\n      col.erase(t);\n    }\n    row.emplace(r, c);\n\
    \    col.emplace(c, r);\n    counts.push_back(int(row.size()));\n  }\n  std::vector<Cell>\
    \ last;\n  for (auto [r, c] : row) {\n    last.push_back({r, c});\n  }\n  return\
    \ {std::move(counts), std::move(last)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OverwritingRookStream.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OverwritingRookStream.hpp
layout: document
title: "\u540C\u884C\u30FB\u540C\u5217\u306E\u99D2\u3092\u8FFD\u3044\u51FA\u3059\u30EB\
  \u30FC\u30AF\u914D\u7F6E\u5217\u3092\u51E6\u7406\u3059\u308B"
---

空盤に駒を順に置く。置く直前にその行と列にいた駒をすべて除く。各時点で残る駒数と最終配置を求める。

## API

`overwriting_rook_stream(h,w,placements)`。新しい位置は盤内、初期駒はなし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverwritingRookStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=overwriting_rook_stream(3,3,{{0,0},{1,1},{0,1}}); assert((s.first==std::vector<int>{1,2,1}));
}
~~~
{% endraw %}

## 正当性

各行と列に残る駒は高々一つ。行→列と列→行の辞書を両方向で更新すれば、同じ駒を二重に除かず一手を処理できる。

## 計算量・制約

$M$ 操作・最大同時駒数 $K$ として時間 $O(M\log(K+2))$、出力を含む空間 $O(M+K)$。
