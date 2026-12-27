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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DualCoastDrainage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualCoastDrainage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DualCoastDrainage.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DualCoastDrainage.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualCoastDrainage.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> dual_coast_drainage(const Matrix &a) {\n  auto [h,\
    \ w] = detail::shape(a);\n  std::vector<unsigned char> seen(h * w);\n  for (int\
    \ b = 0; b < 2; ++b) {\n    int bit = 1 << b;\n    std::vector<int> q;\n    auto\
    \ push = [&](int v) {\n      if (!(seen[v] & bit)) {\n        seen[v] |= static_cast<unsigned\
    \ char>(bit);\n        q.push_back(v);\n      }\n    };\n    for (int r = 0; r\
    \ < h && w; ++r) {\n      push(r * w + (b ? w - 1 : 0));\n    }\n    for (int\
    \ c = 0; c < w && h; ++c) {\n      push((b ? h - 1 : 0) * w + c);\n    }\n   \
    \ for (std::size_t i = 0; i < q.size(); ++i) {\n      int v = q[i];\n      for\
    \ (int d = 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c = v % w\
    \ + detail::dc[d];\n        if (r >= 0 && c >= 0 && r < h && c < w && a[r][c]\
    \ >= a[v / w][v % w]) {\n          push(r * w + c);\n        }\n      }\n    }\n\
    \  }\n  std::vector<Cell> ans;\n  for (int v = 0; v < h * w; ++v) {\n    if (seen[v]\
    \ == 3) {\n      ans.push_back({v / w, v % w});\n    }\n  }\n  return ans;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DualCoastDrainage.hpp
  requiredBy:
  - tests/sequence_grid2_11_samples.cpp
  - tests/sequence_grid2_11.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DualCoastDrainage.hpp
layout: document
title: "\u4E0B\u308A\u307E\u305F\u306F\u6C34\u5E73\u79FB\u52D5\u3067\u4E8C\u3064\u306E\
  \u6D77\u5CB8\u3078\u6D41\u308C\u51FA\u305B\u308B\u30BB\u30EB\u3092\u5217\u6319\u3059\
  \u308B"
---

標高盤の上辺・左辺を一方の海、下辺・右辺を他方の海とする。セルから、標高の上がらない4近傍移動でどちらの海にも個別に到達できる出発地点をすべて求める。

## API

`dual_coast_drainage(heights)`。下降は狭義でなく同標高も通行可。各海への経路は別々でよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualCoastDrainage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=dual_coast_drainage({{1,2},{3,4}});
    assert((a==std::vector<Cell>{{0,1},{1,0},{1,1}}));
}
~~~
{% endraw %}

## 正当性

水の流れを逆向きにすると、海岸の種セルから標高の下がらない経路を伸ばせる。各海ごとの多始点探索の共通部分が、両方に流出できるセルに厳密に対応する。

## 計算量・制約

時間・領域 $O(HW)$。
