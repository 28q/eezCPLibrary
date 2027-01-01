---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoardDictionaryWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardDictionaryWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoardDictionaryWords.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BoardDictionaryWords.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardDictionaryWords.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<std::string> board_dictionary_words(const\
    \ Bits &g,\n                                                       const std::vector<std::string>\
    \ &dict) {\n  auto [h, w] = detail::shape(g);\n  if (h > 12 || w > 12 ||\n   \
    \   dict.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1))\
    \ {\n    throw std::invalid_argument(\"size\");\n  }\n  auto valid = [](char c)\
    \ { return c >= 'a' && c <= 'z'; };\n  for (auto const &row : g) {\n    for (char\
    \ c : row) {\n      if (!valid(c)) {\n        throw std::invalid_argument(\"board\
    \ letter\");\n      }\n    }\n  }\n  struct Node {\n    std::array<int, 26> next{};\n\
    \    int word = -1;\n  };\n  std::vector<Node> trie(1);\n  for (int i = 0; i <\
    \ static_cast<int>(dict.size()); ++i) {\n    const auto &s = dict[i];\n    if\
    \ (s.empty() || s.size() > 10) {\n      throw std::invalid_argument(\"word length\"\
    );\n    }\n    int t = 0;\n    for (char c : s) {\n      if (!valid(c)) {\n  \
    \      throw std::invalid_argument(\"word letter\");\n      }\n      int k = c\
    \ - 'a';\n      if (!trie[t].next[k]) {\n        if (trie.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ {\n          throw std::length_error(\"trie\");\n        }\n        trie[t].next[k]\
    \ = static_cast<int>(trie.size());\n        trie.emplace_back();\n      }\n  \
    \    t = trie[t].next[k];\n    }\n    if (trie[t].word < 0) {\n      trie[t].word\
    \ = i;\n    }\n  }\n  std::vector<bool> hit(dict.size()), used(h * w);\n  auto\
    \ dfs = [&](auto &&self, int r, int c, int t) -> void {\n    int v = r * w + c,\
    \ u = trie[t].next[g[r][c] - 'a'];\n    if (!u || used[v]) {\n      return;\n\
    \    }\n    if (trie[u].word >= 0) {\n      hit[trie[u].word] = true;\n    }\n\
    \    used[v] = true;\n    for (int d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d],\
    \ x = c + detail::dc[d];\n      if (y >= 0 && y < h && x >= 0 && x < w) {\n  \
    \      self(self, y, x, u);\n      }\n    }\n    used[v] = false;\n  };\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      dfs(dfs,\
    \ r, c, 0);\n    }\n  }\n  std::vector<std::string> ans;\n  for (std::size_t i\
    \ = 0; i < hit.size(); ++i) {\n    if (hit[i]) {\n      ans.push_back(dict[i]);\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoardDictionaryWords.hpp
  requiredBy:
  - tests/sequence_grid2_14.cpp
  - tests/sequence_grid2_14_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoardDictionaryWords.hpp
layout: document
title: "\u540C\u3058\u30BB\u30EB\u3092\u4F7F\u3044\u76F4\u3055\u306A\u30444\u8FD1\u508D\
  \u6B69\u884C\u3067\u8AAD\u3081\u308B\u8F9E\u66F8\u8A9E\u3092\u5217\u6319\u3059\u308B"
---

小文字盤と辞書を与える。上下左右に進み、同一語の中で各セルを高々一度通ってつづれる辞書語をすべて列挙する。

## API

`board_dictionary_words(g,dict)`。H,W≤12、語長1..10、英小文字。辞書語をコピーして返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoardDictionaryWords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((board_dictionary_words({"ab","cd"},{"ac","aa","ba","ac"})==std::vector<std::string>{"ac","ba"}));
}
~~~
{% endraw %}

## 正当性

辞書を trie にし、各始点から未訪問の隣接セルだけに進む。trieにない接頭辞はどの辞書語にも延長できない。同じセルを使わない限り、語の訪問経路は漏れなく探索される。

## 計算量・制約

辞書総文字数 $D$、最長語長 $L$、セル数 $S$ として時間 $O(D+S3^L)$、出力を除く領域 $O(D+S)$。
