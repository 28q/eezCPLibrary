---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainEscapeFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainEscapeFill.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainEscapeFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainEscapeFill.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <tuple>\nnamespace eez::daily::board\
    \ {\nstruct TerrainFill {\n    Matrix level;\n    std::int64_t volume;\n};\n//\
    \ Minimal raises that let water drain to the outside on a path of nonincreasing\
    \ heights.\ninline TerrainFill terrain_escape_fill(const Matrix &z) {\n    auto\
    \ [h, w] = detail::shape(z);\n    TerrainFill out{z, 0};\n    if (!h || !w)\n\
    \        return out;\n    using Q = std::tuple<std::int32_t, int, int>;\n    std::priority_queue<Q,\
    \ std::vector<Q>, std::greater<Q>> q;\n    std::vector<bool> seen(h * w);\n  \
    \  auto push = [&](int i, int j, std::int32_t flood) {\n        if (seen[i * w\
    \ + j])\n            return;\n        seen[i * w + j] = true;\n        auto v\
    \ = std::max(z[i][j], flood);\n        out.level[i][j] = v;\n        out.volume\
    \ += std::int64_t(v) - z[i][j];\n        q.emplace(v, i, j);\n    };\n    for\
    \ (int i = 0; i < h; ++i) {\n        push(i, 0, z[i][0]);\n        push(i, w -\
    \ 1, z[i][w - 1]);\n    }\n    for (int j = 0; j < w; ++j) {\n        push(0,\
    \ j, z[0][j]);\n        push(h - 1, j, z[h - 1][j]);\n    }\n    while (!q.empty())\
    \ {\n        auto [v, i, j] = q.top();\n        q.pop();\n        for (int d =\
    \ 0; d < 4; ++d) {\n            int r = i + detail::dr[d], c = j + detail::dc[d];\n\
    \            if (r >= 0 && c >= 0 && r < h && c < w)\n                push(r,\
    \ c, v);\n        }\n    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TerrainEscapeFill.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TerrainEscapeFill.hpp
layout: document
title: "\u5168\u30BB\u30EB\u304B\u3089\u5883\u754C\u3078\u306E\u5024\u975E\u5897\u52A0\
  \u7D4C\u8DEF\u3092\u4FDD\u8A3C\u3059\u308B\u6700\u5C0F\u70B9\u52A0\u7B97"
---

整数標高の盤面に対し、すべてのセルから境界へ高さ非増加の経路ができるように、セルを持ち上げる。各セルに必要な最小の高さと総増加量を求める。

## API

`terrain_escape_fill(z)`（名前空間 `eez::daily::board`）

`TerrainFill{level,volume}`。四近傍で排水し、盤端はそのまま出口。負の標高もよい。`volume` は単位面積での貯水量と同じ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TerrainEscapeFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=terrain_escape_fill({{3,3,3},{3,-1,3},{3,3,3}});
    assert(p.level[1][1]==3 && p.volume==4);
}
~~~
{% endraw %}

## 判定の根拠

あるセルの出口水位は、そこから境界へ至る経路に含まれる元の標高の最大値を、経路全体で最小化した値である。境界から水位の小さい順に広げ、初めて到達した隣の水位を現在水位と隣の標高の大きい方にすれば、この最小値が確定する。親をたどれば非増加経路も実際に存在する。

## 計算量と契約

$N=HW\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
