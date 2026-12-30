---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompassArrowRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompassArrowRetention.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CompassArrowRetention.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CompassArrowRetention.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompassArrowRetention.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::pair<int, Bits>> compass_arrow_retention(const\
    \ Bits &a) {\n  auto [h, w] = detail::shape(a);\n  std::vector<int> l(h, w), r(h,\
    \ -1), t(w, h), b(w, -1);\n  std::string dirs = \"^>v<\";\n  for (int i = 0; i\
    \ < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if (a[i][j] != '.') {\n\
    \        if (dirs.find(a[i][j]) == std::string::npos) {\n          throw std::invalid_argument(\"\
    arrow\");\n        }\n        l[i] = std::min(l[i], j);\n        r[i] = std::max(r[i],\
    \ j);\n        t[j] = std::min(t[j], i);\n        b[j] = std::max(b[j], i);\n\
    \      }\n    }\n  }\n  Bits out = a;\n  int cost = 0;\n  for (int i = 0; i <\
    \ h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if (a[i][j] != '.') {\n\
    \        bool has[] = {t[j]<i, r[i]> j, b[j] > i, l[i] < j};\n        if (has[dirs.find(a[i][j])])\
    \ {\n          continue;\n        }\n        int d = 0;\n        while (d < 4\
    \ && !has[d]) {\n          ++d;\n        }\n        if (d == 4) {\n          return\
    \ {};\n        }\n        out[i][j] = dirs[d];\n        ++cost;\n      }\n   \
    \ }\n  }\n  return std::pair{cost, out};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompassArrowRetention.hpp
  requiredBy:
  - tests/sequence_grid2_29.cpp
  - tests/sequence_grid2_29_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompassArrowRetention.hpp
layout: document
title: "\u65B9\u5411\u4ED8\u304D\u53EF\u8996\u30B0\u30E9\u30D5\u3092\u76E4\u5916\u3078\
  \u9077\u79FB\u3057\u306A\u3044\u3088\u3046\u306B\u3059\u308B\u6700\u5C11\u70B9\u5909\
  \u66F4"
---

空マスと四方向の矢印からなる盤に対し、各矢印に到達した駒がその方向の次の矢印へ直進する。どの矢印から開始しても盤外へ出ないようにする最少の矢印変更数を求める。

## API

`compass_arrow_retention(board)`。文字は . ^ > v < 。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CompassArrowRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=compass_arrow_retention({"^","^"}); assert(p && p->first==1);
}
~~~
{% endraw %}

## 正当性

各矢印の進行方向に別の矢印があれば有限盤の次の状態が常に存在し、いつか循環する。向きが無効な各矢印は少なくとも一回変更が必要。見える相手は他の矢印の位置だけで決まり、各変更は独立である。

## 計算量・制約

時間 $O(HW)$、出力を除く空間 $O(H+W)$。
