---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnstackAndPileCubes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnstackAndPileCubes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UnstackAndPileCubes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UnstackAndPileCubes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnstackAndPileCubes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass UnstackAndPileCubes {\n  std::vector<std::vector<int>> s;\n  std::vector<int>\
    \ loc, pos;\n\npublic:\n  explicit UnstackAndPileCubes(int n) {\n    if (n < 0)\
    \ {\n      throw std::invalid_argument(\"cubes\");\n    }\n    s.resize(n);\n\
    \    loc.resize(n);\n    pos.resize(n);\n    for (int i = 0; i < n; ++i) {\n \
    \     s[i].push_back(i);\n      loc[i] = i;\n    }\n  }\n  void move(int a, int\
    \ b) {\n    int n = s.size();\n    if (a < 0 || a >= n || b < -1 || b >= n) {\n\
    \      throw std::out_of_range(\"cube\");\n    }\n    int p = loc[a], i = pos[a];\n\
    \    if (a == b || (b < 0 && i == 0) || (b >= 0 && p == loc[b] && i > pos[b]))\
    \ {\n      return;\n    }\n    while (int(s[p].size()) > i + 1) {\n      int t\
    \ = s[p].back();\n      s[p].pop_back();\n      s[t].push_back(t);\n      pos[t]\
    \ = 0;\n      loc[t] = t;\n    }\n    s[p].pop_back();\n    int to = b < 0 ? a\
    \ : loc[b];\n    loc[a] = to;\n    pos[a] = s[to].size();\n    s[to].push_back(a);\n\
    \  }\n  std::vector<std::vector<int>> piles() const {\n    std::vector<std::vector<int>>\
    \ r;\n    for (auto const &v : s) {\n      if (!v.empty()) {\n        r.push_back(v);\n\
    \      }\n    }\n    return r;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnstackAndPileCubes.hpp
  requiredBy:
  - tests/sequence_grid2_45_samples.cpp
  - tests/sequence_grid2_45.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnstackAndPileCubes.hpp
layout: document
title: "\u8907\u6570\u30B9\u30BF\u30C3\u30AF\u306E\u6307\u5B9A\u8981\u7D20\u4E0A\u306E\
  \u63A5\u5C3E\u8F9E\u79FB\u52D5\u3068\u5143\u30B9\u30BF\u30C3\u30AF\u3078\u306E\u8FD4\
  \u5374"
---

一個ずつ床に置かれた積木に対し、選んだ積木より上の物を床に戻し、選んだ積木を指定先の山頂または床へ移す。同じ山で既に選んだ積木が指定先より上なら無視する。

## API

`UnstackAndPileCubes(n)` の `move(a,b)`（b=-1は床）と `piles()`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UnstackAndPileCubes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    UnstackAndPileCubes s(3);s.move(1,0);assert(s.piles().size()==2);
}
~~~
{% endraw %}

## 正当性

積木の所属山と高さを保持する。無視する指示を先に除外し、選んだ物の上を各々床へ戻してから指定先の現在の山に追加する。

## 計算量・制約

1手および全山取り出し $O(N)$、空間 $O(N)$。
