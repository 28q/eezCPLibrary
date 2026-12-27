---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCheckerSquarePeeling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCheckerSquarePeeling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GreedyCheckerSquarePeeling.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCheckerSquarePeeling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCheckerSquarePeeling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PeeledCheckerSquare {\n  Cell first;\n  int size;\n};\ninline std::vector<PeeledCheckerSquare>\
    \ greedy_checker_square_peeling(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  std::vector<int> size(h * w);\n  std::priority_queue<std::pair<int, int>> heap;\n\
    \  for (int i = h * w - 1; i >= 0; --i) {\n    int r = i / w, c = i % w;\n   \
    \ size[i] = 1;\n    if (r + 1 < h && c + 1 < w && a[r][c] != a[r + 1][c] && a[r][c]\
    \ != a[r][c + 1] &&\n        a[r][c] == a[r + 1][c + 1]) {\n      size[i] += std::min({size[i\
    \ + w], size[i + 1], size[i + w + 1]});\n    }\n    heap.emplace(size[i], -i);\n\
    \  }\n  std::vector<PeeledCheckerSquare> out;\n  while (!heap.empty()) {\n   \
    \ auto [d, neg] = heap.top();\n    heap.pop();\n    int i = -neg;\n    if (d !=\
    \ size[i]) {\n      continue;\n    }\n    int r = i / w, c = i % w;\n    out.push_back({{r,\
    \ c}, d});\n    for (int y = std::max(0, r - d + 1); y < r + d; ++y) {\n     \
    \ for (int x = std::max(0, c - d + 1); x < c + d; ++x) {\n        int j = y *\
    \ w + x, k = std::max({0, r - y, c - x});\n        if (k < size[j]) {\n      \
    \    size[j] = k;\n          if (k) {\n            heap.emplace(k, -j);\n    \
    \      }\n        }\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GreedyCheckerSquarePeeling.hpp
  requiredBy:
  - tests/sequence_grid2_29_samples.cpp
  - tests/sequence_grid2_29.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GreedyCheckerSquarePeeling.hpp
layout: document
title: "\u6700\u5927\u306E\u5E02\u677E\u6B63\u65B9\u5F62\u3092\u8F9E\u66F8\u9806\u3067\
  \u9806\u6B21\u5207\u308A\u51FA\u3059"
---

二値盤から利用可能な最大の市松模様の正方形を順に切り取る。同じ辺長なら左上の行、列の順に小さいものを優先する。全切り出しの順序を求める。

## API

`greedy_checker_square_peeling(bits)`。全セルをちょうど一度使用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GreedyCheckerSquarePeeling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=greedy_checker_square_peeling({"010","101"}); assert(p.size()==3 && p.front().size==2);
}
~~~
{% endraw %}

## 正当性

各左上位置からの最大辺長をヒープに置く。辺長 d の正方形の除去時、他の候補の辺長も d 以下なので、左上が除去位置から各軸で d 未満しか離れていないものだけが変わる。それらを除去域の上または左に収まる長さへ縮める。各更新域の面積は O(d²)、切り出した d² の和は盤面積。

## 計算量・制約

時間 $O(HW\log(HW+1))$、空間 $O(HW)$。
