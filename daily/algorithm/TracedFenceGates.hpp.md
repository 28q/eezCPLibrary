---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TracedFenceGates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TracedFenceGates.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TracedFenceGates.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TracedFenceGates.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TracedFenceGates.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\n#include\
    \ <string_view>\nnamespace eez::daily::board {\ninline std::size_t traced_fence_gates(std::string_view\
    \ path) {\n  using P = std::pair<std::int64_t, std::int64_t>;\n  if (path.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max())) {\n  \
    \  throw std::length_error(\"path\");\n  }\n  P at{};\n  std::set<P> visited{at};\n\
    \  std::set<std::pair<P, P>> edges;\n  std::size_t count = 0;\n  for (char x :\
    \ path) {\n    auto next = at;\n    switch (x) {\n    case 'N':\n      ++next.first;\n\
    \      break;\n    case 'S':\n      --next.first;\n      break;\n    case 'E':\n\
    \      ++next.second;\n      break;\n    case 'W':\n      --next.second;\n   \
    \   break;\n    default:\n      throw std::invalid_argument(\"move\");\n    }\n\
    \    auto canonical = std::minmax(at, next);\n    bool fresh = edges.emplace(canonical.first,\
    \ canonical.second).second;\n    bool old = !visited.insert(next).second;\n  \
    \  if (fresh && old) {\n      ++count;\n    }\n    at = next;\n  }\n  return count;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TracedFenceGates.hpp
  requiredBy:
  - tests/sequence_grid2_11.cpp
  - tests/sequence_grid2_11_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TracedFenceGates.hpp
layout: document
title: "\u6B69\u3044\u3066\u5F35\u3063\u305F\u683C\u5B50\u8FBA\u306E\u67F5\u304C\u56F2\
  \u3046\u90E8\u5C4B\u306E\u6570\u3092\u6C42\u3081\u308B"
---

格子点から上下左右に1辺ずつ進み、通ったすべての辺に柵を張る。同じ辺を歩き直しても柵を増やさない。最後に外部と分かれた有界領域の数を求める。

## API

`traced_fence_gates(path)`。N,S,E,W で歩行を与える。交差は格子点のみ。領域の広さを展開しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TracedFenceGates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(traced_fence_gates("NESWNESW")==1);
}
~~~
{% endraw %}

## 正当性

柵グラフは歩行から生成されるので常に連結。新しい格子点へ進むと辺・頂点がともに1増え領域数不変。未使用の辺で既存格子点へ進んだ時だけ閉路が1個増え、有界領域が1個生じる（平面グラフの Euler の公式）。

## 計算量・制約

$L$ 歩で時間 $O(L\log L)$、領域 $O(L)$。
