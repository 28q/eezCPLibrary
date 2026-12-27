---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SavedPageStack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SavedPageStack.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SavedPageStack.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SavedPageStack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SavedPageStack.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass SavedPageStack {\n  struct Node {\n\
    \    int value, parent;\n  };\n  std::vector<Node> nodes;\n  std::map<int, int>\
    \ pages;\n  int at = -1;\n\npublic:\n  void append(int x) {\n    if (nodes.size()\
    \ >= std::size_t(std::numeric_limits<int>::max() / 2)) {\n      throw std::length_error(\"\
    notebook too long\");\n    }\n    nodes.push_back({x, at});\n    at = int(nodes.size())\
    \ - 1;\n  }\n  void pop() {\n    if (at >= 0) {\n      at = nodes[at].parent;\n\
    \    }\n  }\n  void save(int page) { pages[page] = at; }\n  void load(int page)\
    \ {\n    auto p = pages.find(page);\n    at = p == pages.end() ? -1 : p->second;\n\
    \  }\n  std::optional<int> top() const {\n    if (at < 0) {\n      return std::nullopt;\n\
    \    }\n    return nodes[at].value;\n  }\n  std::vector<int> values() const {\n\
    \    std::vector<int> v;\n    for (int i = at; i >= 0; i = nodes[i].parent) {\n\
    \      v.push_back(nodes[i].value);\n    }\n    std::reverse(v.begin(), v.end());\n\
    \    return v;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SavedPageStack.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SavedPageStack.hpp
layout: document
title: "\u30B9\u30BF\u30C3\u30AF\u3092\u30DA\u30FC\u30B8\u5225\u306B\u4FDD\u5B58\u30FB\
  \u5FA9\u5E30\u3057\u3066\u672B\u5C3E\u5024\u3092\u53C2\u7167\u3059\u308B"
---

整数列に対する末尾追加・削除に加えて、現在の列をページ番号に上書き保存し、任意のページを読み込む。各操作の直後の末尾と必要な時点の列全体を求める。

## API

`eez::daily::SavedPageStack`

append(x), pop(), save(page), load(page), top(), values() を提供する。 空への pop は変化なし、未保存ページを load すると空列、空の top は nullopt。ページ番号には負の int も使用できる。

**計算量：** 追加は償却 $O(1)$、削除・末尾は $O(1)$、保存・復帰は $O(\log(P+1))$、列の復元は $O(L)$。空間 $O(A+P)$（追加数 $A$、ページ数 $P$）。

## 使用例

~~~cpp
#include "daily/algorithm/SavedPageStack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SavedPageStack q; q.append(7); q.save(3); q.append(8); q.load(3); assert(q.top()==7);
}
~~~

## 成立する理由

追加時に値と直前の末尾番号だけを持つ不変ノードを作る。削除は親へ戻るだけで、ページには末尾番号を一つ記録する。後続の追加が以前の親列や別ページの内容を変更することはない。

**関連問題：** [ABC273E](https://atcoder.jp/contests/abc273/tasks/abc273_e)
