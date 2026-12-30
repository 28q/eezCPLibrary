---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SandcastleWaveTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SandcastleWaveTimes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SandcastleWaveTimes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SandcastleWaveTimes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SandcastleWaveTimes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, Matrix> sandcastle_wave_times(const Bits &a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  int n = h * w;\n  std::vector<int> need(n), q;\n\
    \  Matrix time(h, std::vector<std::int32_t>(w, -1));\n  for (int i = 0; i < n;\
    \ ++i) {\n    char x = a[i / w][i % w];\n    if (x == '.') {\n      time[i / w][i\
    \ % w] = 0;\n      q.push_back(i);\n    } else if (x >= '1' && x <= '9') {\n \
    \     need[i] = x - '0';\n    } else {\n      throw std::invalid_argument(\"strength\"\
    );\n    }\n  }\n  int last = 0;\n  for (std::size_t z = 0; z < q.size(); ++z)\
    \ {\n    int v = q[z];\n    for (int dr = -1; dr <= 1; ++dr) {\n      for (int\
    \ dc = -1; dc <= 1; ++dc) {\n        int r = v / w + dr, c = v % w + dc;\n   \
    \     if (r >= 0 && r < h && c >= 0 && c < w && time[r][c] < 0 && --need[r * w\
    \ + c] == 0) {\n          time[r][c] = time[v / w][v % w] + 1;\n          last\
    \ = std::max(last, time[r][c]);\n          q.push_back(r * w + c);\n        }\n\
    \      }\n    }\n  }\n  return {last, std::move(time)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SandcastleWaveTimes.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SandcastleWaveTimes.hpp
layout: document
title: "\u5404\u30BB\u30EB\u306E\u516B\u8FD1\u508D\u96F6\u500B\u6570\u304C\u95BE\u5024\
  \u4EE5\u4E0A\u3068\u306A\u308B\u53CD\u5FA9\u524A\u9664\u6642\u523B"
---

各マスが更地または強度付きの砂である。波ごとに八近傍の更地数が強度以上の砂が同時に崩れる。各マスが崩れる波の番号と最終崩壊波を求める。

## API

`sandcastle_wave_times(board)`。更地.、強度1〜9。盤外は近傍に数えない（公式設定は外周全て更地）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SandcastleWaveTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [t,g]=sandcastle_wave_times({".11"}); assert(t==2 && g[0][2]==2);
}
~~~
{% endraw %}

## 正当性

各更地をその崩壊時刻順に一度だけ処理し、隣の未崩壊セルの残り強度を減らす。初めて0に達する時刻ではその時刻までの更地により次の波で崩れる。

## 計算量・制約

時間・空間 $O(HW)$。
