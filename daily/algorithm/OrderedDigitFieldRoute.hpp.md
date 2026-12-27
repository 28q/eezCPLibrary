---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDigitFieldRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDigitFieldRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedDigitFieldRoute.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDigitFieldRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDigitFieldRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> ordered_digit_field_route(const Bits &g,\n\
    \                                                             const std::string\
    \ &marks) {\n  auto [h, w] = detail::shape(g);\n  if (marks.empty()) {\n    return\
    \ 0;\n  }\n  if (!h || !w) {\n    return {};\n  }\n  using I = std::int64_t;\n\
    \  constexpr I inf = std::numeric_limits<I>::max() / 2;\n  std::vector<I> d(h\
    \ * w, inf);\n  for (int p = 0; p < h * w; ++p) {\n    if (g[p / w][p % w] ==\
    \ marks[0]) {\n      d[p] = 0;\n    }\n  }\n  for (std::size_t k = 1; k < marks.size();\
    \ ++k) {\n    for (int r = 0; r < h; ++r) {\n      for (int c = 1; c < w; ++c)\
    \ {\n        int p = r * w + c;\n        d[p] = std::min(d[p], d[p - 1] + 1);\n\
    \      }\n      for (int c = w - 2; c >= 0; --c) {\n        int p = r * w + c;\n\
    \        d[p] = std::min(d[p], d[p + 1] + 1);\n      }\n    }\n    for (int r\
    \ = 1; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        int p = r *\
    \ w + c;\n        d[p] = std::min(d[p], d[p - w] + 1);\n      }\n    }\n    for\
    \ (int r = h - 2; r >= 0; --r) {\n      for (int c = 0; c < w; ++c) {\n      \
    \  int p = r * w + c;\n        d[p] = std::min(d[p], d[p + w] + 1);\n      }\n\
    \    }\n    for (int p = 0; p < h * w; ++p) {\n      if (g[p / w][p % w] != marks[k])\
    \ {\n        d[p] = inf;\n      }\n    }\n  }\n  I z = *std::min_element(d.begin(),\
    \ d.end());\n  if (z == inf) {\n    return {};\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedDigitFieldRoute.hpp
  requiredBy:
  - tests/sequence_grid2_39.cpp
  - tests/sequence_grid2_39_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedDigitFieldRoute.hpp
layout: document
title: "\u540C\u3058\u756A\u53F7\u304C\u8907\u6570\u3042\u308B\u683C\u5B50\u3067\u6307\
  \u5B9A\u9806\u306B\u5370\u3092\u8E0F\u3080\u6700\u77ED\u8DDD\u96E2\u3092\u6C42\u3081\
  \u308B"
---

障害物のない文字格子で印列の最初の印から開始し、次の各印を順に少なくとも一度踏む。どの同名セルを使うか選び、上下左右に進む最小歩数を求める。

## API

`ordered_digit_field_route(board,marks)`。同じ印を続けると同セルで達成できる。空の要求は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedDigitFieldRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("SA21"); b.emplace_back("G111");
    assert(ordered_digit_field_route(b,"S12G")==7);
}
~~~
{% endraw %}

## 正当性

前段の到達費用にマンハッタン距離を足した最小値は、全行の左右、次に全列の上下の走査で正確に伝播する。その後で次の印以外を無限に戻す。

## 計算量・制約

印列長 $L$、セル数 $V$ として時間 $O(LV)$、空間 $O(V)$。
