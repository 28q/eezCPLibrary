---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralStarClusters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralStarClusters.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DihedralStarClusters.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralStarClusters.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralStarClusters.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix dihedral_star_clusters(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  int n = h * w, next = 0;\n  std::map<std::vector<std::pair<int, int>>, int>\
    \ ids;\n  Matrix out(h, std::vector<std::int32_t>(w));\n  for (int s = 0; s <\
    \ n; ++s) {\n    if (a[s / w][s % w] == '0' || out[s / w][s % w]) {\n      continue;\n\
    \    }\n    std::vector<int> cells{s};\n    out[s / w][s % w] = -1;\n    for (std::size_t\
    \ j = 0; j < cells.size(); ++j) {\n      int p = cells[j];\n      for (int y =\
    \ -1; y <= 1; ++y) {\n        for (int x = -1; x <= 1; ++x) {\n          int r\
    \ = p / w + y, c = p % w + x;\n          if (r >= 0 && r < h && c >= 0 && c <\
    \ w && a[r][c] == '1' && !out[r][c]) {\n            out[r][c] = -1;\n        \
    \    cells.push_back(r * w + c);\n          }\n        }\n      }\n    }\n   \
    \ std::vector<std::pair<int, int>> key;\n    for (int op = 0; op < 8; ++op) {\n\
    \      std::vector<std::pair<int, int>> v;\n      int loR = std::numeric_limits<int>::max(),\
    \ loC = loR;\n      for (int p : cells) {\n        int r = p / w, c = p % w;\n\
    \        if (op & 1) {\n          std::swap(r, c);\n        }\n        if (op\
    \ & 2) {\n          r = -r;\n        }\n        if (op & 4) {\n          c = -c;\n\
    \        }\n        loR = std::min(loR, r);\n        loC = std::min(loC, c);\n\
    \        v.emplace_back(r, c);\n      }\n      for (auto &[r, c] : v) {\n    \
    \    r -= loR;\n        c -= loC;\n      }\n      std::sort(v.begin(), v.end());\n\
    \      if (key.empty() || v < key) {\n        key = std::move(v);\n      }\n \
    \   }\n    auto [it, inserted] = ids.try_emplace(std::move(key), next + 1);\n\
    \    if (inserted) {\n      ++next;\n    }\n    for (int p : cells) {\n      out[p\
    \ / w][p % w] = it->second;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DihedralStarClusters.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DihedralStarClusters.hpp
layout: document
title: "\u56DE\u8EE2\u30FB\u53CD\u8EE2\u30FB\u5E73\u884C\u79FB\u52D5\u3067\u4E00\u81F4\
  \u3059\u308B\u661F\u56E3\u3092\u540C\u3058\u7A2E\u985E\u306B\u5206\u985E\u3059\u308B"
---

二値の星図から8近傍でつながる星団を取り出す。同じ形を回転・鏡映・平行移動した星団に同じ種類番号を割り当てた盤を求める。

## API

`dihedral_star_clusters(stars)`。90度単位の回転・鏡映を許す。拡大や縮小は許さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DihedralStarClusters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=dihedral_star_clusters({"10001","11011"}); assert(a[0][0]==1 && a[0][4]==1);
}
~~~
{% endraw %}

## 正当性

各連結成分について8通りの座標変換を施し、それぞれを左上原点に平行移動して座標列をソートする。最小の列は許した変換で一致する場合に限り等しい正規形となる。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。正規形は座標列の辞書順で確定的に比較する。
