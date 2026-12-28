---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PolarEdgeJigsaw.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PolarEdgeJigsaw.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PolarEdgeJigsaw.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PolarEdgeJigsaw.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PolarEdgeJigsaw.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PolarEdgeAssembly {\n  std::uint64_t count = 0;\n  std::vector<std::pair<int,\
    \ int>> example;\n};\ninline PolarEdgeAssembly polar_edge_jigsaw(int h, int w,\
    \ const std::vector<std::string> &a) {\n  int n = a.size();\n  if (n > 9 || h\
    \ < 1 || w < 1 || std::int64_t(h) * w != n) {\n    throw std::invalid_argument(\"\
    tiles\");\n  }\n  std::vector<std::vector<std::string>> rot(n);\n  for (int i\
    \ = 0; i < n; ++i) {\n    auto s = a[i];\n    if (s.size() != 4) {\n      throw\
    \ std::invalid_argument(\"four edges\");\n    }\n    for (char c : s) {\n    \
    \  if (!(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z')) {\n        throw std::invalid_argument(\"\
    letter\");\n      }\n    }\n    do {\n      rot[i].push_back(s);\n      std::rotate(s.begin(),\
    \ s.begin() + 1, s.end());\n    } while (s != a[i]);\n  }\n  auto fits = [](char\
    \ x, char y) { return (x >= 'a' ? x - 'a' + 'A' : x - 'A' + 'a') == y; };\n  std::vector<std::pair<int,\
    \ int>> path(n);\n  std::vector<const std::string *> edge(n);\n  PolarEdgeAssembly\
    \ z;\n  auto dfs = [&](auto &&self, int p, unsigned used) -> void {\n    if (p\
    \ == n) {\n      if (z.count++ == 0) {\n        z.example = path;\n      }\n \
    \     return;\n    }\n    for (int i = 0; i < n; ++i) {\n      if (!(used >> i\
    \ & 1U)) {\n        for (int t = 0; t < int(rot[i].size()); ++t) {\n         \
    \ auto &e = rot[i][t];\n          if ((p >= w && !fits((*edge[p - w])[2], e[0]))\
    \ ||\n              (p % w && !fits((*edge[p - 1])[1], e[3]))) {\n           \
    \ continue;\n          }\n          path[p] = {i, t};\n          edge[p] = &e;\n\
    \          self(self, p + 1, used | (1U << i));\n        }\n      }\n    }\n \
    \ };\n  dfs(dfs, 0, 0);\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PolarEdgeJigsaw.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PolarEdgeJigsaw.hpp
layout: document
title: "\u6975\u6027\u4ED8\u304D\u306E\u8FBA\u3092\u6301\u3064\u6B63\u65B9\u5F62\u30BF\
  \u30A4\u30EB\u306E\u6574\u5408\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
---

最大9枚の番号付き正方形タイルを回転させ長方形を埋める。隣辺は同じ英字の大文字と小文字でなければならない。全配置数と一実現例を求める。

## API

`polar_edge_jigsaw(h,w,tiles)`。上右下左の4英字。反転不可。タイル自体の回転対称は重複させない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PolarEdgeJigsaw.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=polar_edge_jigsaw(1,1,{"RRRR"});assert(z.count==1);
}
~~~
{% endraw %}

## 正当性

行優先で上と左の一致を確かめながら未使用ピースの各向きを置く。各完成盤の配置順は一意。表示の変わらない回転だけを除き重複なく数える。

## 計算量・制約

最悪時間 $O(N!4^N N)$、補助空間 $O(N)$、$N=HW\le9$。
