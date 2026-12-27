---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VisitedCellSkipWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitedCellSkipWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/VisitedCellSkipWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/VisitedCellSkipWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitedCellSkipWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <iterator>\n\
    namespace eez::daily::board {\ninline std::optional<Cell> visited_cell_skip_walk(int\
    \ h, int w, Cell p, const std::string &s) {\n  if (h <= 0 || w <= 0 || p.r < 0\
    \ || p.r >= h || p.c < 0 || p.c >= w) {\n    throw std::invalid_argument(\"start\"\
    );\n  }\n  using Runs = std::map<int, int>;\n  std::map<int, Runs> row, col;\n\
    \  auto put = [](Runs &m, int x) {\n    int l = x, r = x;\n    auto i = m.lower_bound(x);\n\
    \    if (i != m.end() && i->first == x + 1) {\n      r = i->second;\n      i =\
    \ m.erase(i);\n    }\n    if (i != m.begin()) {\n      auto j = std::prev(i);\n\
    \      if (j->second == x - 1) {\n        l = j->first;\n        m.erase(j);\n\
    \      }\n    }\n    m.emplace(l, r);\n  };\n  auto mark = [&]() {\n    put(row[p.r],\
    \ p.c);\n    put(col[p.c], p.r);\n  };\n  mark();\n  for (char a : s) {\n    if\
    \ (a == 'E' || a == 'W') {\n      auto it = std::prev(row[p.r].upper_bound(p.c));\n\
    \      p.c = a == 'E' ? it->second + 1 : it->first - 1;\n    } else if (a == 'N'\
    \ || a == 'S') {\n      auto it = std::prev(col[p.c].upper_bound(p.r));\n    \
    \  p.r = a == 'S' ? it->second + 1 : it->first - 1;\n    } else {\n      throw\
    \ std::invalid_argument(\"compass\");\n    }\n    if (p.r < 0 || p.c < 0 || p.r\
    \ >= h || p.c >= w) {\n      return {};\n    }\n    mark();\n  }\n  return p;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VisitedCellSkipWalk.hpp
  requiredBy:
  - tests/sequence_grid2_28.cpp
  - tests/sequence_grid2_28_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VisitedCellSkipWalk.hpp
layout: document
title: "\u901A\u904E\u6E08\u307F\u306E\u9023\u7D9A\u533A\u9593\u3092\u98DB\u3073\u8D8A\
  \u3048\u308B\u65B9\u4F4D\u547D\u4EE4\u6B69\u884C"
---

盤の寸法、出発点と方位命令列に対し、各命令で指定方向の最初の未訪問マスまで飛ぶ。盤外に出ず完走できるかと終点を求める。

## API

`visited_cell_skip_walk(h,w,start,commands)`。命令は NESW、盤を確保しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisitedCellSkipWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=visited_cell_skip_walk(2,4,{0,1},"ESWN"); assert(!p);
}
~~~
{% endraw %}

## 正当性

訪問マスを行と列の両方で極大な閉区間として保つ。現在地を含む区間の一つ先が、命令方向で最初の未訪問マスである。到着後は左右に隣接する区間だけを併合する。

## 計算量・制約

命令数 $L$ に対して時間 $O(L\log(L+2))$、空間 $O(L+1)$。
