---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BoundedFlow.hpp
    title: "\u4E0A\u4E0B\u9650\u5236\u7D04\u4ED8\u304D\u30D5\u30ED\u30FC\u306E\u5B9F\
      \u884C\u53EF\u80FD\u6027"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryDominoWitness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryDominoWitness.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MandatoryDominoWitness.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryDominoWitness.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryDominoWitness.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/BoundedFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::optional<std::vector<std::pair<Cell,\
    \ Cell>>> mandatory_domino_witness(const Bits &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  int n = h * w;\n  if (n > std::numeric_limits<int>::max() - 5) {\n    throw\
    \ std::length_error(\"graph\");\n  }\n  int src = n, dst = n + 1;\n  std::vector<eez::daily::BoundedFlowEdge>\
    \ e;\n  struct Link {\n    int i, j;\n    std::size_t id;\n  };\n  std::vector<Link>\
    \ links;\n  for (int i = 0; i < n; ++i) {\n    int r = i / w, c = i % w;\n   \
    \ char x = a[r][c];\n    if (x == '1') {\n      continue;\n    }\n    if (x !=\
    \ '?' && x != '2') {\n      throw std::invalid_argument(\"tile\");\n    }\n  \
    \  if ((r + c) % 2) {\n      e.push_back({i, dst, x == '2', 1});\n    } else {\n\
    \      e.push_back({src, i, x == '2', 1});\n      for (int k = 0; k < 4; ++k)\
    \ {\n        int y = r + detail::dr[k], z = c + detail::dc[k];\n        if (y\
    \ >= 0 && y < h && z >= 0 && z < w && a[y][z] != '1') {\n          int j = y *\
    \ w + z;\n          links.push_back({i, j, e.size()});\n          e.push_back({i,\
    \ j, 0, 1});\n        }\n      }\n    }\n  }\n  e.push_back({dst, src, 0, n /\
    \ 2});\n  auto flow = eez::daily::bounded_circulation(n + 2, e);\n  if (!flow)\
    \ {\n    return std::nullopt;\n  }\n  std::vector<std::pair<Cell, Cell>> out;\n\
    \  for (auto l : links) {\n    if ((*flow)[l.id]) {\n      out.push_back({{l.i\
    \ / w, l.i % w}, {l.j / w, l.j % w}});\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn:
  - daily/graph/BoundedFlow.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/MandatoryDominoWitness.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MandatoryDominoWitness.hpp
layout: document
title: "\u6307\u5B9A\u30BB\u30EB\u3092\u5FC5\u305A\u30C9\u30DF\u30CE\u3067\u8986\u3046\
  \u6DF7\u5408\u6577\u304D\u8A70\u3081\u3092\u69CB\u6210\u3059\u308B"
---

1マス駒でしか覆えないセル、ドミノで必ず覆うセル、自由セルが与えられる。各マスをちょうど1回覆うドミノ・1マス駒の配置を求める。

## API

`mandatory_domino_witness(board)`。文字1・2・?を使用。不能なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryDominoWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=mandatory_domino_witness({"2?1"}); assert(a && a->size()==1);
}
~~~
{% endraw %}

## 正当性

市松色で二部化し、ドミノを隣接点間の単位流とする。2のセルには容量下限1、?には下限0、1のセルは不使用とし、終端から始端へ戻す辺を加える。整数循環流が敷き詰めと一致する。

## 計算量・制約

$S=HW$ として時間 $O(S^3)$、空間 $O(S)$（使用する下限制約付きフローの一般保証）。
