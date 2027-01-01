---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredHopscotchPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredHopscotchPaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColoredHopscotchPaths.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredHopscotchPaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredHopscotchPaths.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t colored_hopscotch_paths(const Matrix &a, std::uint32_t\
    \ mod) {\n  auto [h, w] = detail::shape(a);\n  if (!mod) {\n    throw std::invalid_argument(\"\
    zero modulus\");\n  }\n  if (!h || !w) {\n    return 0;\n  }\n  using U = std::uint32_t;\n\
    \  using W = std::uint64_t;\n  struct Fen {\n    std::vector<U> t;\n    explicit\
    \ Fen(int n = 0) : t(n + 1) {}\n    U sum(int i, U p) const {\n      W v = 0;\n\
    \      for (; i > 0; i -= i & -i) {\n        v += t[i];\n      }\n      return\
    \ v % p;\n    }\n    void add(int i, U v, U p) {\n      for (std::size_t j = static_cast<std::size_t>(i)\
    \ + 1; j < t.size(); j += j & -j) {\n        t[j] = (W(t[j]) + v) % p;\n     \
    \ }\n    }\n  };\n  std::map<int, std::vector<int>> cols;\n  for (auto &row :\
    \ a) {\n    for (int c = 0; c < w; ++c) {\n      cols[row[c]].push_back(c);\n\
    \    }\n  }\n  std::map<int, Fen> trees;\n  for (auto &[k, v] : cols) {\n    std::sort(v.begin(),\
    \ v.end());\n    v.erase(std::unique(v.begin(), v.end()), v.end());\n    trees.try_emplace(k,\
    \ v.size());\n  }\n  Fen all(w);\n  std::vector<U> row(w);\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int k = a[r][c];\n \
    \     auto &v = cols[k];\n      int j = std::lower_bound(v.begin(), v.end(), c)\
    \ - v.begin();\n      row[c] = r == 0 && c == 0 ? 1 % mod : (W(all.sum(c, mod))\
    \ + mod - trees[k].sum(j, mod)) % mod;\n    }\n    for (int c = 0; c < w; ++c)\
    \ {\n      int k = a[r][c];\n      auto &v = cols[k];\n      all.add(c, row[c],\
    \ mod);\n      trees[k].add(std::lower_bound(v.begin(), v.end(), c) - v.begin(),\
    \ row[c], mod);\n    }\n  }\n  return row.back();\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColoredHopscotchPaths.hpp
  requiredBy:
  - tests/sequence_grid2_17_samples.cpp
  - tests/sequence_grid2_17.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColoredHopscotchPaths.hpp
layout: document
title: "\u884C\u30FB\u5217\u304C\u3068\u3082\u306B\u5897\u52A0\u3057\u96A3\u63A5\u5024\
  \u304C\u7570\u306A\u308B\u683C\u5B50\u7D4C\u8DEF\u6570"
---

色付き格子で行・列がともに大きく色が異なるマスへ跳ぶとき、左上から右下へ至る跳び方の数を求める。

## API

`colored_hopscotch_paths(colors, mod)`。色は任意の int32。空盤では0、1マスでは1を指定法で返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredHopscotchPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(colored_hopscotch_paths({{1,2},{1,3}},100)==1);
}
~~~
{% endraw %}

## 正当性

前の各行の全経路数から同色の経路数を引く。どちらも現在列未満の接頭和で、同一行の更新は行末まで遅延する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。各色の列を個別に圧縮する。
