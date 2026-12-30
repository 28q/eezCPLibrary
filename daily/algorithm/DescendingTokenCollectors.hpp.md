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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingTokenCollectors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingTokenCollectors.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DescendingTokenCollectors.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingTokenCollectors.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingTokenCollectors.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct DescendingCollection {\n  int count;\n \
    \ std::array<int, 3> columns;\n};\ninline DescendingCollection descending_token_collectors(const\
    \ Bits &a, int radius) {\n  auto [h, w] = detail::bits(a);\n  if (w < 3 || w >\
    \ 20 || h > 20 || radius < 0) {\n    throw std::invalid_argument(\"board or radius\"\
    );\n  }\n  DescendingCollection best{-1, {}};\n  for (int x = 0; x < w; ++x) {\n\
    \    for (int y = x + 1; y < w; ++y) {\n      for (int z = y + 1; z < w; ++z)\
    \ {\n        std::array cols{x, y, z};\n        auto cur = a;\n        int score\
    \ = 0;\n        for (int line = h; line > 0; --line) {\n          std::array<int,\
    \ 3> hits{-1, -1, -1};\n          for (int j = 0; j < 3; ++j) {\n            int\
    \ shortest = std::numeric_limits<int>::max();\n            for (int c = 0; c <\
    \ w; ++c) {\n              for (int r = line - 1; r >= 0; --r) {\n           \
    \     if (cur[r][c] == '1') {\n                  int d = line - r + std::abs(cols[j]\
    \ - c);\n                  if (d <= radius && d < shortest) {\n              \
    \      shortest = d;\n                    hits[j] = r * w + c;\n             \
    \     }\n                }\n              }\n            }\n          }\n    \
    \      for (int i : hits) {\n            if (i >= 0 && cur[i / w][i % w] == '1')\
    \ {\n              cur[i / w][i % w] = '0';\n              ++score;\n        \
    \    }\n          }\n        }\n        if (score > best.count) {\n          best\
    \ = {score, cols};\n        }\n      }\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DescendingTokenCollectors.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DescendingTokenCollectors.hpp
layout: document
title: "\u4E09\u5217\u306E\u6307\u5B9A\u6E90\u306B\u3088\u308B\u8DDD\u96E2\u5236\u7D04\
  \u4ED8\u304D\u540C\u6642\u524A\u9664\u306E\u6700\u5927\u524A\u9664\u6570"
---

盤面の最下行の一つ下に三つの回収点を異なる列に置く。各手で距離上限以内の最寄りのコマを同時回収し、残りが一行落ちる。回収できるコマの最大数を求める。

## API

`descending_token_collectors(board, radius)`。1 はコマ。距離はマンハッタン距離、同距離なら左の列。同一コマは1個に数える。幅3以上、各辺20以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingTokenCollectors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=descending_token_collectors({"111"},1); assert(a.count==3);
}
~~~
{% endraw %}

## 正当性

回収点の三列を全列挙する。回収判定には全て同じ盤を用い、三点の選択が揃ってから除去する。経過手数だけ回収線を上げればコマを物理的に落とす必要はない。

## 計算量・制約

時間 $O(\binom W3 H^2W)$、空間 $O(HW)$。
