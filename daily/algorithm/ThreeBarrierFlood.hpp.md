---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBarrierFlood.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBarrierFlood.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeBarrierFlood.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBarrierFlood.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBarrierFlood.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ThreeBarrierPlan {\n  int dry;\n  std::array<Cell,\
    \ 3> walls;\n};\ninline std::optional<ThreeBarrierPlan> three_barrier_flood(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (h > 8 || w > 8) {\n \
    \   throw std::invalid_argument(\"board exceeds 8x8\");\n  }\n  std::vector<int>\
    \ open;\n  std::uint64_t dry = 0, source = 0, left = 0, right = 0;\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int v = r * w\
    \ + c;\n      auto bit = std::uint64_t(1) << v;\n      if (c) {\n        left\
    \ |= bit;\n      }\n      if (c + 1 < w) {\n        right |= bit;\n      }\n \
    \     switch (a[r][c]) {\n      case 0:\n        dry |= bit;\n        open.push_back(v);\n\
    \        break;\n      case 1:\n        break;\n      case 2:\n        source\
    \ |= bit;\n        break;\n      default:\n        throw std::invalid_argument(\"\
    cell\");\n      }\n    }\n  }\n  if (open.size() < 3) {\n    return std::nullopt;\n\
    \  }\n  ThreeBarrierPlan best{-1, {}};\n  auto n = open.size();\n  for (std::size_t\
    \ i = 0; i < n; ++i) {\n    for (auto j = i + 1; j < n; ++j) {\n      for (auto\
    \ k = j + 1; k < n; ++k) {\n        std::uint64_t free = dry ^ ((std::uint64_t(1)\
    \ << open[i]) | (std::uint64_t(1) << open[j]) |\n                            \
    \        (std::uint64_t(1) << open[k])),\n                      wet = source;\n\
    \        for (;;) {\n          auto near = ((wet & left) >> 1) | ((wet & right)\
    \ << 1) | (wet >> w) | (wet << w);\n          auto extended = wet | (near & free);\n\
    \          if (extended == wet) {\n            break;\n          }\n         \
    \ wet = extended;\n        }\n        int score = std::popcount(free & ~wet);\n\
    \        if (score > best.dry) {\n          best = {score,\n                 \
    \ {{{open[i] / w, open[i] % w},\n                    {open[j] / w, open[j] % w},\n\
    \                    {open[k] / w, open[k] % w}}}};\n        }\n      }\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeBarrierFlood.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeBarrierFlood.hpp
layout: document
title: "3\u500B\u306E\u58C1\u3067\u683C\u5B50\u306E\u6C34\u306E\u5E83\u304C\u308A\u3092\
  \u906E\u308A\u6B8B\u308B\u7A7A\u5730\u3092\u6700\u5927\u5316\u3059\u308B"
---

8×8以下の盤に壁・空地・水源を与える。空地をちょうど3個壁に変えた後、水が辺を共有する全空地へ広がる。濡れずに残る空地数を最大化する。

## API

`three_barrier_flood(a)`。0=空、1=壁、2=水源。壁にできる空地が3未満なら空。水が来なくても3壁は必須。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeBarrierFlood.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=three_barrier_flood({{2,0,0,0,0}});
    assert(b && b->dry==1);
}
~~~
{% endraw %}

## 正当性

空地から3個の非順序組を列挙し、壁にした経路を完全に除いて全水源から到達可能なセルを求める。固定盤の各列端をマスクして64bitのシフトで4近傍を同時展開する。到達できない残りの空地数を最大化すればよい。

## 計算量・制約

空地 $E$、盤面 $S=HW\le64$ として時間 $O(S+\binom E3 S)$、補助領域 $O(E)$。
