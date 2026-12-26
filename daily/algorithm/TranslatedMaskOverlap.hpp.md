---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TranslatedMaskOverlap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TranslatedMaskOverlap.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TranslatedMaskOverlap.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TranslatedMaskOverlap.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TranslatedMaskOverlap.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MaskTranslation {\n  int overlap;\n  Cell translation;\n};\ninline\
    \ MaskTranslation translated_mask_overlap(const Bits &a, const Bits &b) {\n  auto\
    \ points = [](const Bits &g) {\n    auto [h, w] = detail::bits(g);\n    std::vector<Cell>\
    \ p;\n    for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n\
    \        if (g[i][j] == '1') {\n          p.push_back({i, j});\n        }\n  \
    \    }\n    }\n    return p;\n  };\n  auto p = points(a), q = points(b);\n  std::map<std::pair<int,\
    \ int>, int> hits;\n  for (auto s : p) {\n    for (auto t : q) {\n      ++hits[{t.r\
    \ - s.r, t.c - s.c}];\n    }\n  }\n  MaskTranslation result{0, {0, 0}};\n  for\
    \ (auto [v, k] : hits) {\n    if (k > result.overlap) {\n      result = {k, {v.first,\
    \ v.second}};\n    }\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TranslatedMaskOverlap.hpp
  requiredBy:
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TranslatedMaskOverlap.hpp
layout: document
title: "\u4E8C\u3064\u306E\u56F3\u5F62\u3092\u5E73\u884C\u79FB\u52D5\u3067\u91CD\u306D\
  \u3066\u6700\u5927\u4E00\u81F4\u6570\u3092\u6C42\u3081\u308B"
---

二つの二値長方形に対し、第一の図形の黒セルを整数ベクトルで平行移動して、第二の黒セルと重なる個数を最大にする。盤外へのはみ出しは許す。

## API

`translated_mask_overlap(a,b)`。1が黒。最大値が正なら同点の (行差,列差) の辞書順最小を返す。どちらかに黒セルが無ければ (0,0)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TranslatedMaskOverlap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=translated_mask_overlap({"11"},{"011"});
    assert(r.overlap==2&&(r.translation==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

1組の黒セルが重なる移動ベクトルは座標差ただ一つ。すべての対の座標差を数えると、ベクトルごとの頻度が移動後の重なり数になる。

## 計算量・制約

両盤のセル数合計 $N$、黒セル数 $A,B$、異なる差数 $D$ として時間 $O(N+AB\log(D+2))$、領域 $O(A+B+D)$。
