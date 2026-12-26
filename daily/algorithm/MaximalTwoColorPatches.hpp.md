---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximalTwoColorPatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximalTwoColorPatches.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximalTwoColorPatches.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximalTwoColorPatches.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximalTwoColorPatches.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<std::array<int, 4>> maximal_two_color_patches(const\
    \ Bits &a) {\n  auto [h, w] = detail::shape(a);\n  if (h > 20 || w > 20) {\n \
    \   throw std::length_error(\"side > 20\");\n  }\n  std::vector<unsigned char>\
    \ covered(h * h * w * w), seen(h * w);\n  std::vector<int> q;\n  std::vector<std::array<int,\
    \ 4>> out;\n  auto id = [&](int t, int l, int b, int r) { return ((t * w + l)\
    \ * h + b) * w + r; };\n  for (int dh = h; dh > 0; --dh) {\n    for (int dw =\
    \ w; dw > 0; --dw) {\n      for (int t = 0; t + dh <= h; ++t) {\n        for (int\
    \ l = 0; l + dw <= w; ++l) {\n          int b = t + dh - 1, r = l + dw - 1;\n\
    \          bool found = covered[id(t, l, b, r)];\n          if (!found) {\n  \
    \          std::fill(seen.begin(), seen.end(), 0);\n            std::array<int,\
    \ 256> cnt{};\n            int colors = 0, multi = 0;\n            for (int u\
    \ = t; u <= b && colors <= 2; ++u) {\n              for (int v = l; v <= r &&\
    \ colors <= 2; ++v) {\n                int s = u * w + v;\n                if\
    \ (seen[s]) {\n                  continue;\n                }\n              \
    \  char x = a[u][v];\n                int f = ++cnt[static_cast<unsigned char>(x)];\n\
    \                if (f == 1) {\n                  ++colors;\n                }\n\
    \                if (f == 2) {\n                  ++multi;\n                }\n\
    \                seen[s] = 1;\n                q.assign(1, s);\n             \
    \   for (std::size_t z = 0; z < q.size(); ++z) {\n                  int i = q[z];\n\
    \                  for (int k = 0; k < 4; ++k) {\n                    int y =\
    \ i / w + detail::dr[k], c = i % w + detail::dc[k];\n                    if (t\
    \ <= y && y <= b && l <= c && c <= r && !seen[y * w + c] && a[y][c] == x) {\n\
    \                      seen[y * w + c] = 1;\n                      q.push_back(y\
    \ * w + c);\n                    }\n                  }\n                }\n \
    \             }\n            }\n            found = colors == 2 && multi == 1;\n\
    \            if (found) {\n              out.push_back({t, l, b + 1, r + 1});\n\
    \            }\n          }\n          if (found) {\n            if (dh > 1) {\n\
    \              covered[id(t + 1, l, b, r)] = 1;\n              covered[id(t, l,\
    \ b - 1, r)] = 1;\n            }\n            if (dw > 1) {\n              covered[id(t,\
    \ l + 1, b, r)] = 1;\n              covered[id(t, l, b, r - 1)] = 1;\n       \
    \     }\n          }\n        }\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximalTwoColorPatches.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximalTwoColorPatches.hpp
layout: document
title: "\u4E8C\u8272\u306E\u9023\u7D50\u6210\u5206\u6761\u4EF6\u3092\u6E80\u305F\u3059\
  \u6975\u5927\u9577\u65B9\u5F62\u3092\u5217\u6319\u3059\u308B"
---

文字盤の長方形で、ちょうど二色が現れ、一色が1連結成分、他色が2成分以上であるものを考える。他のそのような長方形に含まれないものをすべて求める。

## API

`maximal_two_color_patches(board)` は `{top,left,bottom,right}` の配列を返す。下端・右端を含まない。英字以外も使用可。各辺20以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximalTwoColorPatches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(maximal_two_color_patches({"ABA"}).size()==1);
}
~~~
{% endraw %}

## 正当性

各長方形を独立に洪水探索し条件を判定する。大きい長方形から順に、有効な上位長方形が存在するという印を各辺を1縮めた子へ伝播する。印を受けなかった有効長方形だけが極大である。

## 計算量・制約

時間 $O(H^3 W^3)$、空間 $O(H^2W^2)$。
