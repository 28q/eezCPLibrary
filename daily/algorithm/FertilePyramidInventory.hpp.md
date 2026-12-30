---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FertilePyramidInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FertilePyramidInventory.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FertilePyramidInventory.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FertilePyramidInventory.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FertilePyramidInventory.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<std::int64_t, std::int64_t> fertile_pyramid_inventory(const\
    \ Bits &a) {\n  auto [h, w] = detail::bits(a);\n  auto count = [&](bool flip)\
    \ {\n    std::vector<int> prev(w), next(w);\n    std::int64_t ans = 0;\n    for\
    \ (int i = 0; i < h; ++i) {\n      int r = flip ? i : h - 1 - i;\n      for (int\
    \ c = 0; c < w; ++c) {\n        if (a[r][c] == '0') {\n          next[c] = 0;\n\
    \          continue;\n        }\n        next[c] = 1 + (c && c + 1 < w ? std::min({prev[c\
    \ - 1], prev[c], prev[c + 1]}) : 0);\n        ans += next[c] - 1;\n      }\n \
    \     prev.swap(next);\n    }\n    return ans;\n  };\n  return {count(false),\
    \ count(true)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FertilePyramidInventory.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FertilePyramidInventory.hpp
layout: document
title: "\u4E8C\u50241\u30BB\u30EB\u306E\u307F\u304B\u3089\u306A\u308B\u4E0A\u4E0B\u5411\
  \u304D\u4E8C\u7B49\u8FBA\u4E09\u89D2\u5F62\u306E\u500B\u6570"
---

二値盤の1だけでできる高さ2以上の二等辺三角形を数える。頂点から1段進むごとに、連続する底辺の幅は2マス増える。上向きと下向きを区別する。

## API

`fertile_pyramid_inventory(bits)`。頂点や底辺だけでなく内部も全て1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FertilePyramidInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=fertile_pyramid_inventory({"010","111"}); assert(p.first==1 && p.second==0);
}
~~~
{% endraw %}

## 正当性

各頂点からの最大高さは、次段の左・中・右の最大高さの最小に1を足した値。三つの小三角形の和集合が必要な底の部分をちょうど覆う。最大高さ h から高さ2以上が h−1 個得られ、上下を逆にしても同じ。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
