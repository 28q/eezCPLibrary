---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_02.cpp
    title: tests/sequence_grid2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DungeonInitialHealth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DungeonInitialHealth.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DungeonInitialHealth.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DungeonInitialHealth.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DungeonInitialHealth.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t dungeon_initial_health(const Matrix& delta){\n    auto\
    \ [h,w]=detail::shape(delta);if(!h||!w)throw std::invalid_argument(\"empty\");\n\
    \    std::vector<std::int64_t> need(w,std::numeric_limits<std::int64_t>::max());need.back()=1;\n\
    \    for(int r=h-1;r>=0;--r)for(int c=w-1;c>=0;--c){\n        auto exit=need[c];if(c+1<w)exit=std::min(exit,need[c+1]);\n\
    \        need[c]=std::max<std::int64_t>(1,exit-delta[r][c]);\n    }\n    return\
    \ need[0];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DungeonInitialHealth.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DungeonInitialHealth.hpp
layout: document
title: "\u5358\u8ABF\u306A\u7D4C\u8DEF\u3067\u4F53\u529B\u3092\u5E38\u306B\u6B63\u306B\
  \u4FDD\u3064\u6700\u5C0F\u521D\u671F\u5024"
---

各マスに体力増減がある盤で、左上と右下を含む右・下移動経路のすべての時点で体力を正に保つ。必要な最小初期体力を求める。

## API

`dungeon_initial_health(delta)`。非空の32ビット整数表。最初のマスの効果も適用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DungeonInitialHealth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(dungeon_initial_health({{-2,-3,3},{-5,-10,1},{10,30,-5}})==7);
}
~~~
{% endraw %}

## 正当性

セルを出た後で必要な体力は、次に進めるセルのうち最も小さい必要量。現在セルの増減を差し引き、入場前にも正であるため1との最大を取る。終点の通過後は1が必要。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。結果は符号付き64ビット。
