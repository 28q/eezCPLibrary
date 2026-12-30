---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularDigMilestones.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularDigMilestones.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularDigMilestones.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularDigMilestones.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ DigRect {\n    int top, bottom, left, right;\n};\ninline std::vector<std::optional<std::size_t>>\n\
    rectangular_dig_milestones(int h, int w, const std::vector<Cell> &events,\n  \
    \                         const std::vector<DigRect> &regions) {\n    detail::positive(h,\
    \ w);\n    if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 4)\n  \
    \      throw std::length_error(\"range tree size\");\n    int width = 2 * w;\n\
    \    std::size_t inf = std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>\
    \ a(std::size_t(4) * h * w, inf);\n    auto at = [&](int i, int j) -> std::size_t\
    \ & { return a[std::size_t(i) * width + j]; };\n    for (std::size_t i = 0; i\
    \ < events.size(); ++i) {\n        auto [r, c] = events[i];\n        if (r < 0\
    \ || r >= h || c < 0 || c >= w)\n            throw std::invalid_argument(\"bad\
    \ dig coordinate\");\n        at(r + h, c + w) = std::min(at(r + h, c + w), i\
    \ + 1);\n    }\n    for (int i = h; i < 2 * h; ++i)\n        for (int j = w -\
    \ 1; j; --j)\n            at(i, j) = std::max(at(i, 2 * j), at(i, 2 * j + 1));\n\
    \    for (int i = h - 1; i; --i)\n        for (int j = 1; j < 2 * w; ++j)\n  \
    \          at(i, j) = std::max(at(2 * i, j), at(2 * i + 1, j));\n    std::vector<std::optional<std::size_t>>\
    \ out;\n    out.reserve(regions.size());\n    for (auto [r, b, c, d] : regions)\
    \ {\n        if (r < 0 || r > b || b > h || c < 0 || c > d || d > w)\n       \
    \     throw std::invalid_argument(\"bad rectangle\");\n        std::size_t ans\
    \ = 0;\n        auto visit = [&](int i) {\n            for (int x = c + w, y =\
    \ d + w; x < y; x /= 2, y /= 2) {\n                if (x & 1)\n              \
    \      ans = std::max(ans, at(i, x++));\n                if (y & 1)\n        \
    \            ans = std::max(ans, at(i, --y));\n            }\n        };\n   \
    \     for (int x = r + h, y = b + h; x < y; x /= 2, y /= 2) {\n            if\
    \ (x & 1)\n                visit(x++);\n            if (y & 1)\n             \
    \   visit(--y);\n        }\n        if (ans == inf)\n            out.push_back(std::nullopt);\n\
    \        else\n            out.push_back(ans);\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangularDigMilestones.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangularDigMilestones.hpp
layout: document
title: "\u77E9\u5F62\u5185\u306E\u5168\u30BB\u30EB\u304C\u633F\u5165\u6E08\u307F\u306B\
  \u306A\u308B\u6700\u65E9\u6642\u523B"
---

整数格子のセルを順に選択済みにする。各指定長方形について、内部の全セルが選択済みになる最初の操作回数を求める。 各矩形の最初の完了時刻または未完了を返す。

## API

`rectangular_dig_milestones(h,w,events,regions)`（名前空間 `eez::daily::board`）

正の盤。`DigRect{top,bottom,left,right}` の行列区間は半開。重複発掘・重複領域・交差を許す。空領域の答えは0、一度も揃わない領域は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangularDigMilestones.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=rectangular_dig_milestones(1,2,{{0,1},{0,1},{0,0}},{{0,1,0,2}}); assert(r[0]==3);
}
~~~
{% endraw %}

## 判定の根拠

セルの最初の発掘時刻を記録し、未発掘を無限大にする。領域内の最後の発掘時刻はその最大値なので、静的二次元区間木で時間順のシミュレーションを繰り返さずに問い合わせできる。

## 計算量と契約

イベント数 $E$、領域数 $Q$ として時間 $O(HW+E+Q\log(H+1)\log(W+1))$、返値を除く領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
