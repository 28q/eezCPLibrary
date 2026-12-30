---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RunwayRampLines.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunwayRampLines.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RunwayRampLines.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RunwayRampLines.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunwayRampLines.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<std::vector<int>, std::vector<int>> runway_ramp_lines(const\
    \ Matrix &a,\n                                                               \
    \        int length) {\n  auto [h, w] = detail::shape(a);\n  if (length <= 0 ||\
    \ !h || !w) {\n    throw std::invalid_argument(\"dimensions or ramp\");\n  }\n\
    \  std::pair<std::vector<int>, std::vector<int>> out;\n  for (int axis = 0; axis\
    \ < 2; ++axis) {\n    int lines = axis ? w : h, len = axis ? h : w;\n    for (int\
    \ s = 0; s < lines; ++s) {\n      auto at = [&](int j) { return axis ? a[j][s]\
    \ : a[s][j]; };\n      bool valid = true;\n      for (int l = 0; l < len;) {\n\
    \        int r = l + 1;\n        while (r < len && at(r) == at(l)) {\n       \
    \   ++r;\n        }\n        if (r < len && std::abs(std::int64_t(at(r)) - at(l))\
    \ > 1) {\n          valid = false;\n          break;\n        }\n        int ends\
    \ = (l > 0 && at(l - 1) > at(l)) + (r < len && at(r) > at(l));\n        if (std::int64_t(ends)\
    \ * length > r - l) {\n          valid = false;\n          break;\n        }\n\
    \        l = r;\n      }\n      if (valid) {\n        (axis ? out.second : out.first).push_back(s);\n\
    \      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RunwayRampLines.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RunwayRampLines.hpp
layout: document
title: "\u96A3\u63A5\u5DEE \xB11 \u306E\u6BB5\u5DEE\u3054\u3068\u306B\u9577\u3055\
  \ L \u306E\u5E73\u5766\u533A\u9593\u3092\u5272\u308A\u5F53\u3066\u308B\u884C\u30FB\
  \u5217"
---

高さの整数盤と斜面長 L に対し、各行・列を一端から他端へ移動可能にできるか求める。高さ差1の段では低い側に L セルの平坦地が必要で、斜面同士は一セルも共有できない。

## API

`runway_ramp_lines(a,length)`。行と列は個別に判定する。異なる路線の斜面の干渉は考えない。長さは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RunwayRampLines.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=runway_ramp_lines({{2,1,1,1,2}},2);
    assert(p.first.empty()&&p.second.size()==5);
}
~~~
{% endraw %}

## 正当性

段差に接する低地上の斜面位置は必然的に決まる。一定高さの連ごとに、左が高ければ冒頭 L セル、右が高ければ末尾 L セルが必要。同じ連に必要な長さの和と連長を比較すれば、重なりも同時に判定できる。

## 計算量・制約

時間 $O(HW)$、結果を除く追加領域 $O(1)$。縦横正。
