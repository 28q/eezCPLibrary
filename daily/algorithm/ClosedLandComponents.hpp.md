---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedLandComponents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedLandComponents.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClosedLandComponents.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedLandComponents.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedLandComponents.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClosedLandProfile {\n  std::vector<int> area;\n  int total = 0;\n\
    \  Matrix label;\n};\ninline ClosedLandProfile closed_land_components(const Bits\
    \ &g) {\n  auto [h, w] = detail::bits(g);\n  ClosedLandProfile z;\n  z.label =\
    \ Matrix(h, std::vector<int>(w, -1));\n  std::vector<bool> seen(h * w);\n  for\
    \ (int p = 0; p < h * w; ++p) {\n    if (!seen[p] && g[p / w][p % w] == '1') {\n\
    \      seen[p] = true;\n      std::vector<int> q{p};\n      bool edge = false;\n\
    \      for (std::size_t i = 0; i < q.size(); ++i) {\n        int v = q[i], r =\
    \ v / w, c = v % w;\n        edge |= !r || !c || r + 1 == h || c + 1 == w;\n \
    \       for (int d = 0; d < 4; ++d) {\n          int a = r + detail::dr[d], b\
    \ = c + detail::dc[d];\n          if (a >= 0 && a < h && b >= 0 && b < w && !seen[a\
    \ * w + b] && g[a][b] == '1') {\n            seen[a * w + b] = true;\n       \
    \     q.push_back(a * w + b);\n          }\n        }\n      }\n      if (!edge)\
    \ {\n        int id = z.area.size();\n        z.area.push_back(q.size());\n  \
    \      z.total += int(q.size());\n        for (int v : q) {\n          z.label[v\
    \ / w][v % w] = id;\n        }\n      }\n    }\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClosedLandComponents.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClosedLandComponents.hpp
layout: document
title: "\u5916\u5468\u306B\u9054\u3057\u306A\u3044\u9678\u5730\u3060\u3051\u306E\u6210\
  \u5206\u30FB\u9762\u7A4D\u30FB\u6240\u5C5E\u3092\u307E\u3068\u3081\u3066\u6C42\u3081\
  \u308B"
---

陸と水の二値格子を与える。四近傍の陸だけを使ってどの盤外辺にも達しない陸成分を列挙し、各面積・総セル数・各セルの成分番号を求める。

## API

`closed_land_components(bits)`。APIでは1が陸。0が陸の入力は反転して渡す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClosedLandComponents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("000");b.emplace_back("010");b.emplace_back("000"); auto z=closed_land_components(b);assert(z.area.size()==1 && z.total==1);
}
~~~
{% endraw %}

## 正当性

四近傍成分ごとに全セルを探索し、端に一度でも触れた成分は全体を除く。残りのセルだけに成分番号を付ける。

## 計算量・制約

時間・空間 $O(HW)$。
