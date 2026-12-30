---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSkewerPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSkewerPacking.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedSkewerPacking.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSkewerPacking.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSkewerPacking.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int ordered_skewer_packing(const Bits &a, std::string order = \"RGW\"\
    ) {\n  auto [h, w] = detail::shape(a);\n  if (order.size() != 3 || order[0] ==\
    \ order[1] || order[0] == order[2] || order[1] == order[2]) {\n    throw std::invalid_argument(\"\
    three distinct colors\");\n  }\n  int ans = 0;\n  if (!h || !w) {\n    return\
    \ 0;\n  }\n  for (std::int64_t d = 0; d < std::int64_t(h) + w - 1; ++d) {\n  \
    \  int blank = 0, hor = -1, ver = -1;\n    int low = static_cast<int>(std::max<std::int64_t>(0,\
    \ d - w + 1)),\n        high = static_cast<int>(std::min<std::int64_t>(h - 1,\
    \ d));\n    for (int r = low; r <= high; ++r) {\n      int c = int(d - r);\n \
    \     bool g = a[r][c] == order[1];\n      int H = g && c && c + 1 < w && a[r][c\
    \ - 1] == order[0] && a[r][c + 1] == order[2]\n                  ? 1 + std::max(blank,\
    \ hor)\n                  : -1;\n      int V = g && r && r + 1 < h && a[r - 1][c]\
    \ == order[0] && a[r + 1][c] == order[2]\n                  ? 1 + std::max(blank,\
    \ ver)\n                  : -1;\n      blank = std::max({blank, hor, ver});\n\
    \      hor = H;\n      ver = V;\n    }\n    ans += std::max({blank, hor, ver});\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedSkewerPacking.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedSkewerPacking.hpp
layout: document
title: "\u4E09\u8272\u306E\u6307\u5B9A\u30D1\u30BF\u30FC\u30F3\u3092\u306A\u3059\u6C34\
  \u5E73\u30FB\u5782\u76F4\u4E09\u9023\u7D9A\u30BB\u30EB\u306E\u6700\u5927\u975E\u91CD\
  \u8907\u9078\u629E"
---

三種類の異なる色の盤で、指定の三色が順に並ぶ横右・縦下の連続三マスを一本の串とする。マスを共有せずに選べる最多本数を求める。

## API

`ordered_skewer_packing(colors, order="RGW")`。order は相異なる3バイト。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedSkewerPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(ordered_skewer_packing({"RGW","RGW"})==2);
}
~~~
{% endraw %}

## 正当性

共通マスを持つなら、二本でその色が串の何番目かは同じである。平行な異なる串は重ならず、縦横の串が重なるのは中心が一致するか、同じ反対角線上で隣接する場合だけ。反対角線を独立に処理し、直前の中心が未使用・横・縦の三状態で最大化する。

## 計算量・制約

時間 $O(HW)$、入力を除く追加空間 $O(1)$。
