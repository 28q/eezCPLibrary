---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentScoreDie.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentScoreDie.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ComponentScoreDie.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentScoreDie.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentScoreDie.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct DieComponentTour {\n  std::int64_t score;\n\
    \  Cell at;\n  int direction;\n};\ninline DieComponentTour component_score_die(const\
    \ Matrix &a, std::uint64_t steps) {\n  auto [h, w] = detail::shape(a);\n  if (h\
    \ < 2 || w < 2) {\n    throw std::invalid_argument(\"board size\");\n  }\n  std::vector<std::int64_t>\
    \ value(h * w);\n  std::vector<bool> seen(h * w);\n  for (int s = 0; s < h * w;\
    \ ++s) {\n    if (seen[s]) {\n      continue;\n    }\n    auto x = a[s / w][s\
    \ % w];\n    if (x <= 0) {\n      throw std::invalid_argument(\"score\");\n  \
    \  }\n    std::vector<int> cells{s};\n    seen[s] = true;\n    for (std::size_t\
    \ i = 0; i < cells.size(); ++i) {\n      int v = cells[i];\n      for (int d =\
    \ 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n\
    \        if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && a[r][c]\
    \ == x) {\n          seen[r * w + c] = true;\n          cells.push_back(r * w\
    \ + c);\n        }\n      }\n    }\n    for (int v : cells) {\n      value[v]\
    \ = static_cast<std::int64_t>(cells.size()) * x;\n    }\n  }\n  int top = 1, bottom\
    \ = 6;\n  std::array<int, 4> side{2, 3, 5, 4};\n  int r = 0, c = 0, d = 1;\n \
    \ std::int64_t sum = 0;\n  for (std::uint64_t k = 0; k < steps; ++k) {\n    int\
    \ y = r + detail::dr[d], x = c + detail::dc[d];\n    if (y < 0 || y >= h || x\
    \ < 0 || x >= w) {\n      d ^= 2;\n    }\n    r += detail::dr[d];\n    c += detail::dc[d];\n\
    \    int old = top;\n    top = side[d ^ 2];\n    side[d ^ 2] = bottom;\n    bottom\
    \ = side[d];\n    side[d] = old;\n    auto gain = value[r * w + c];\n    if (sum\
    \ > std::numeric_limits<std::int64_t>::max() - gain) {\n      throw std::overflow_error(\"\
    score\");\n    }\n    sum += gain;\n    d = (d + 4 + (bottom > a[r][c]) - (bottom\
    \ < a[r][c])) % 4;\n  }\n  return {sum, {r, c}, d};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComponentScoreDie.hpp
  requiredBy:
  - tests/sequence_grid2_10_samples.cpp
  - tests/sequence_grid2_10.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComponentScoreDie.hpp
layout: document
title: "\u30C0\u30A4\u30B9\u306E\u5E95\u9762\u3068\u7740\u5730\u70B9\u3092\u6BD4\u8F03\
  \u3057\u3066\u5411\u304D\u3092\u6C7A\u3081\u540C\u5024\u9818\u57DF\u306E\u5F97\u70B9\
  \u3092\u7A4D\u3080"
---

正の整数盤の左上から東向きにダイスを転がす。はみ出すなら反転して進み、着地点の値と同じ4連結領域の大きさ×その値を加算する。底面値の大小で次の進行方向を決める。

## API

`component_score_die(a,steps)`。縦横2以上。初期の上・下・北・南・西・東は 1,6,2,5,4,3。底が大なら時計回り、小なら反時計回り。加算結果は int64 内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComponentScoreDie.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(component_score_die({{1,2},{3,4}},1).score==2);
}
~~~
{% endraw %}

## 正当性

各同値連結成分を1回ずつ塗り、全セルに着地得点を保存する。その後は移動方向と6面の値を更新すれば各歩のコストは一定。セルの値をダイスにコピーする操作とは異なる。

## 計算量・制約

$S=HW$、歩数 $K$ として時間 $O(S+K)$、領域 $O(S)$。
