---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LabeledGapErasureList.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabeledGapErasureList.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LabeledGapErasureList.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabeledGapErasureList.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LabeledGapErasureList.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass\
    \ LabeledGapErasureList {\n  struct Node {\n    int label, l = -1, r = -1;\n \
    \   bool live = true;\n  };\n  std::vector<Node> nodes;\n  std::map<int, int>\
    \ index;\n  int locate(int label) const {\n    auto it = index.find(label);\n\
    \    if (it == index.end() || !nodes[it->second].live) {\n      throw std::invalid_argument(\"\
    missing live label\");\n    }\n    return it->second;\n  }\n\npublic:\n  explicit\
    \ LabeledGapErasureList(int first = 0) : nodes{{first}}, index{{first, 0}} {}\n\
    \  void insert_after(int at, int label) {\n    int p = locate(at);\n    if (index.contains(label))\
    \ {\n      throw std::invalid_argument(\"label has been used\");\n    }\n    if\
    \ (nodes.size() >= std::size_t(std::numeric_limits<int>::max() / 2)) {\n     \
    \ throw std::length_error(\"too many nodes\");\n    }\n    int id = int(nodes.size()),\
    \ q = nodes[p].r;\n    nodes.push_back({label, p, q, true});\n    index[label]\
    \ = id;\n    nodes[p].r = id;\n    if (q >= 0) {\n      nodes[q].l = id;\n   \
    \ }\n  }\n  struct Removed {\n    int count;\n    std::int64_t sum;\n  };\n  Removed\
    \ erase_between(int x, int y) {\n    int p = locate(x), q = locate(y);\n    if\
    \ (p == q) {\n      return {0, 0};\n    }\n    int l = p, r = p;\n    while (l\
    \ != q && r != q) {\n      if (l >= 0) {\n        l = nodes[l].l;\n      }\n \
    \     if (r >= 0) {\n        r = nodes[r].r;\n      }\n    }\n    if (l == q)\
    \ {\n      std::swap(p, q);\n    }\n    Removed z{};\n    for (int j = nodes[p].r;\
    \ j != q; j = nodes[j].r) {\n      nodes[j].live = false;\n      ++z.count;\n\
    \      z.sum += nodes[j].label;\n    }\n    nodes[p].r = q;\n    nodes[q].l =\
    \ p;\n    return z;\n  }\n  bool contains(int x) const {\n    auto it = index.find(x);\n\
    \    return it != index.end() && nodes[it->second].live;\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LabeledGapErasureList.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LabeledGapErasureList.hpp
layout: document
title: "\u6307\u5B9A\u30E9\u30D9\u30EB\u76F4\u5F8C\u306E\u633F\u5165\u3068\u4E8C\u30E9\
  \u30D9\u30EB\u9593\u306E\u4E00\u62EC\u6D88\u53BB\u3092\u884C\u3046"
---

一意なラベル列に、指定した要素の直後への挿入と、二つの現存ラベルの間の全消去を行う。各消去で取り除いた個数とラベル和を求める。

## API

`eez::daily::LabeledGapErasureList(first=0)`

insert_after(at,label)、erase_between(x,y) が count と sum、contains(label) が生存判定。 挿入に使う int ラベルは過去にも使われていないこと。両端の指定順は任意。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $T$ 個のラベルに対し構築以降の挿入・生存照会 $O(\log T)$、$D$ 点の消去 $O(\log T+D)$。合計領域 $O(T)$。

## 使用例

~~~cpp
#include "daily/algorithm/LabeledGapErasureList.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LabeledGapErasureList s; s.insert_after(0,9); s.insert_after(9,2); auto z=s.erase_between(2,0); assert(z.count==1 && z.sum==9);
}
~~~

## 成立する理由

双方向リストで一方の指定端から左右を同じペースで進み、相手を先に見つけた向きだけ消す。遠い側まで全走査せず、たどる長さは消去数に比例。各点は全操作を通じ高々一度しか消えない。

**関連問題：** [ABC421F](https://atcoder.jp/contests/abc421/tasks/abc421_f)
