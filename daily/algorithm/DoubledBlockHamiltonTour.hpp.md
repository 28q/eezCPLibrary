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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubledBlockHamiltonTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubledBlockHamiltonTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DoubledBlockHamiltonTour.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubledBlockHamiltonTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubledBlockHamiltonTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::string> doubled_block_hamilton_tour(const Bits\
    \ &a) {\n  auto [h, w] = detail::bits(a);\n  int n = h * w;\n  if (!n || a[0][0]\
    \ == '0') {\n    return {};\n  }\n  if (n > INT32_MAX / 4) {\n    throw std::length_error(\"\
    expanded board\");\n  }\n  std::vector<int> nxt(4 * n);\n  int open = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i / w][i % w] == '1') {\n      ++open;\n\
    \      for (int k = 0; k < 4; ++k) {\n        nxt[4 * i + k] = 4 * i + (k + 1)\
    \ % 4;\n      }\n    }\n  }\n  std::vector<bool> seen(n);\n  std::vector<int>\
    \ order{0};\n  seen[0] = true;\n  for (std::size_t t = 0; t < order.size(); ++t)\
    \ {\n    int i = order[t];\n    for (int d = 0; d < 4; ++d) {\n      int r = i\
    \ / w + detail::dr[d], c = i % w + detail::dc[d];\n      if (r < 0 || c < 0 ||\
    \ r >= h || c >= w || a[r][c] == '0') {\n        continue;\n      }\n      int\
    \ j = r * w + c;\n      if (seen[j]) {\n        continue;\n      }\n      seen[j]\
    \ = true;\n      order.push_back(j);\n      int u = std::min(i, j), v = std::max(i,\
    \ j);\n      if (i / w == j / w) {\n        std::swap(nxt[4 * u + 1], nxt[4 *\
    \ v + 3]);\n      } else {\n        std::swap(nxt[4 * u + 2], nxt[4 * v]);\n \
    \     }\n    }\n  }\n  if (int(order.size()) != open) {\n    return {};\n  }\n\
    \  auto point = [&](int i) {\n    int b = i / 4, t = i % 4;\n    return Cell{2\
    \ * (b / w) + (t >= 2), 2 * (b % w) + (t == 1 || t == 2)};\n  };\n  std::string\
    \ s;\n  s.reserve(4 * open);\n  int i = 0;\n  do {\n    int j = nxt[i];\n    auto\
    \ p = point(i), q = point(j);\n    s += q.r < p.r ? 'N' : q.r > p.r ? 'S' : q.c\
    \ < p.c ? 'W' : 'E';\n    i = j;\n  } while (i != 0);\n  return s;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubledBlockHamiltonTour.hpp
  requiredBy:
  - tests/sequence_grid2_29_samples.cpp
  - tests/sequence_grid2_29.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubledBlockHamiltonTour.hpp
layout: document
title: "2\u500D\u62E1\u5927\u3057\u305F\u7A7A\u5730\u3092\u5168\u30DE\u30B9\u4E00\u5EA6\
  \u305A\u3064\u5DE1\u308B\u9589\u8DEF\u3092\u69CB\u6210\u3059\u308B"
---

各マスが一様な2×2区画に対応する空地・建物の盤に対し、展開後の左上から空きセルをすべて一度ずつ巡って戻る直交移動列を求める。

## API

`doubled_block_hamilton_tour(open)`。1は2×2の空地区画、0は建物。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DoubledBlockHamiltonTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits blocks;
    blocks.emplace_back("11");
    blocks.emplace_back("01");
    auto p = doubled_block_hamilton_tour(blocks);
    assert(p && p->size() == 12);
    int row = 0, col = 0;
    bool visited[4][4] = {};
    for (char step : *p) {
        assert(row >= 0 && row < 4 && col >= 0 && col < 4);
        assert(blocks[row / 2][col / 2] == '1' && !visited[row][col]);
        visited[row][col] = true;
        row += (step == 'S') - (step == 'N');
        col += (step == 'E') - (step == 'W');
    }
    assert(row == 0 && col == 0);
}
~~~
{% endraw %}

## 正当性

空地区画が連結であることは必要。各空地区画に4マスの時計回り閉路を作り、元盤の全域木の各辺に沿って、接する二つの閉路の対向する辺を入れ替える。各操作は二閉路を一閉路にするので全域木を処理した後は全セル一巡となる。

## 計算量・制約

時間・空間ともに $O(HW)$。展開後のセル数が int に収まる盤を扱う。
