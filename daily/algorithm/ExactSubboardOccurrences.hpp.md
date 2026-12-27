---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSubboardOccurrences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSubboardOccurrences.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactSubboardOccurrences.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSubboardOccurrences.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSubboardOccurrences.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<Cell> exact_subboard_occurrences(const\
    \ Bits &a, const Bits &pattern) {\n  auto [h, w] = detail::shape(a);\n  auto [ph,\
    \ pw] = detail::shape(pattern);\n  if (!ph || !pw) {\n    throw std::invalid_argument(\"\
    empty pattern\");\n  }\n  if (ph > h || pw > w) {\n    return {};\n  }\n  struct\
    \ Node {\n    std::array<int, 256> go{};\n    int fail = 0, id = -1;\n  };\n \
    \ std::vector<Node> tree(1);\n  std::vector<int> word;\n  for (auto &row : pattern)\
    \ {\n    int t = 0;\n    for (unsigned char x : row) {\n      if (!tree[t].go[x])\
    \ {\n        int j = tree.size();\n        tree[t].go[x] = j;\n        tree.emplace_back();\n\
    \      }\n      t = tree[t].go[x];\n    }\n    if (tree[t].id < 0) {\n      tree[t].id\
    \ = static_cast<int>(word.size());\n    }\n    word.push_back(tree[t].id);\n \
    \ }\n  std::queue<int> q;\n  for (auto edge : tree[0].go) {\n    if (edge) {\n\
    \      q.push(edge);\n    }\n  }\n  while (!q.empty()) {\n    int t = q.front();\n\
    \    q.pop();\n    for (int x = 0; x < 256; ++x) {\n      int &c = tree[t].go[x];\n\
    \      if (c) {\n        tree[c].fail = tree[tree[t].fail].go[x];\n        q.push(c);\n\
    \      } else {\n        c = tree[tree[t].fail].go[x];\n      }\n    }\n  }\n\
    \  std::vector<int> pi(ph);\n  for (int i = 1; i < ph; ++i) {\n    int k = pi[i\
    \ - 1];\n    while (k && word[k] != word[i]) {\n      k = pi[k - 1];\n    }\n\
    \    if (word[k] == word[i]) {\n      ++k;\n    }\n    pi[i] = k;\n  }\n  std::vector<int>\
    \ matched(w);\n  std::vector<Cell> out;\n  for (int r = 0; r < h; ++r) {\n   \
    \ int t = 0;\n    for (int c = 0; c < w; ++c) {\n      t = tree[t].go[static_cast<unsigned\
    \ char>(a[r][c])];\n      int v = tree[t].id;\n      int &k = matched[c];\n  \
    \    while (k && word[k] != v) {\n        k = pi[k - 1];\n      }\n      if (word[k]\
    \ == v) {\n        ++k;\n      }\n      if (k == ph) {\n        out.push_back({r\
    \ - ph + 1, c - pw + 1});\n        k = pi[k - 1];\n      }\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactSubboardOccurrences.hpp
  requiredBy:
  - tests/sequence_grid2_19_samples.cpp
  - tests/sequence_grid2_19.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactSubboardOccurrences.hpp
layout: document
title: "\u77E9\u5F62\u30D1\u30BF\u30FC\u30F3\u3068\u5B8C\u5168\u306B\u4E00\u81F4\u3059\
  \u308B\u5168\u3066\u306E\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

文字盤と長方形の文字パターンに対し、回転や反転をせずパターンが一致する全ての左上位置を求める。

## API

`exact_subboard_occurrences(text,pattern)`。正の高さ幅のパターンを指定する。文字はバイト単位。ハッシュや確率的な一致判定は使用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactSubboardOccurrences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(exact_subboard_occurrences({"aaa","aaa"},{"aa","aa"}).size()==2);
}
~~~
{% endraw %}

## 正当性

パターン各行を同一長の辞書として Aho–Corasick 法で各行の一致を行IDへ変換する。同じ列端で縦に行ID列がパターンの行ID列と等しければ矩形全体が一致する。縦照合は KMP 法で行う。

## 計算量・制約

本文・パターンの面積を $S,P$、文字集合サイズを $\sigma=256$、本文幅 $W$、出力数 $Z$ として時間 $O(S+\sigma P+Z)$、空間 $O(\sigma P+W+Z)$。
