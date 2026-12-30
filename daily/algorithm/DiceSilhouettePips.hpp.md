---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSilhouettePips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSilhouettePips.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiceSilhouettePips.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSilhouettePips.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSilhouettePips.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DiceSilhouette {\n  int cells = 0, pips = 0;\n};\ninline std::vector<DiceSilhouette>\
    \ dice_silhouette_pips(const Bits &a) {\n  auto [h, w] = detail::shape(a);\n \
    \ std::vector<int> id(h * w, -1);\n  for (auto &r : a) {\n    for (char x : r)\
    \ {\n      if (x != '.' && x != '*' && x != 'X') {\n        throw std::invalid_argument(\"\
    image\");\n      }\n    }\n  }\n  std::vector<DiceSilhouette> out;\n  for (int\
    \ round = 0; round < 2; ++round) {\n    std::vector<bool> seen(h * w);\n    auto\
    \ eligible = [&](int p) { return round ? a[p / w][p % w] == 'X' : a[p / w][p %\
    \ w] != '.'; };\n    for (int s = 0; s < h * w; ++s) {\n      if (!seen[s] &&\
    \ eligible(s)) {\n        int k;\n        if (round) {\n          k = id[s];\n\
    \          ++out[k].pips;\n        } else {\n          k = out.size();\n     \
    \     out.emplace_back();\n        }\n        std::vector<int> q{s};\n       \
    \ seen[s] = true;\n        for (std::size_t i = 0; i < q.size(); ++i) {\n    \
    \      int p = q[i];\n          if (!round) {\n            ++out[k].cells;\n \
    \           id[p] = k;\n          }\n          for (int d = 0; d < 4; ++d) {\n\
    \            int r = p / w + detail::dr[d], c = p % w + detail::dc[d];\n     \
    \       if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && eligible(r\
    \ * w + c)) {\n              seen[r * w + c] = true;\n              q.push_back(r\
    \ * w + c);\n            }\n          }\n        }\n      }\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiceSilhouettePips.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiceSilhouettePips.hpp
layout: document
title: "\u8272\u4ED8\u304D\u753B\u50CF\u306E\u9023\u7D50\u6210\u5206\u3068\u5185\u90E8\
  \u30E9\u30D9\u30EB\u6210\u5206\u306E\u500B\u6570"
---

背景・本体・目の3色の盤を与える。背景以外の四連結成分が一つのサイコロ、その中の目の連結成分が一つの点を表す。各サイコロの点の数と面積を求める。

## API

`dice_silhouette_pips(board)`。背景はドット、本体はアスタリスク、目はX。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiceSilhouettePips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("X*X");assert(dice_silhouette_pips(b)[0].pips==2);
}
~~~
{% endraw %}

## 正当性

まず非背景成分にラベルを割り当てる。次にXだけで成分を数え、それを含む一つのサイコロに加算する。

## 計算量・制約

時間・空間 $O(HW)$。
