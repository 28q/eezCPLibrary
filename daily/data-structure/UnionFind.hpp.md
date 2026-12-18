---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':warning:'
    path: data-structure/UnionFind.hpp
    title: data-structure/UnionFind.hpp
  - icon: ':warning:'
    path: tests/daily.cpp
    title: tests/daily.cpp
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-unionfind.test.cpp
    title: verify/verify-yosupo-ds/yosupo-unionfind.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
    title: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/data-structure/UnionFind.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary\n#pragma once\n\n\
    #include<cstdint>\n#include<vector>\nusing namespace std;\n\nstruct UnionFind{\n\
    \tprivate:\n\tvector<int32_t> p;\n\tpublic:\n\texplicit UnionFind(uint32_t n)\
    \ : p(n,-1){}\n\t[[gnu::always_inline]]\n\tinline bool same(int32_t x,int32_t\
    \ y) noexcept{\n\t\tint32_t* const __restrict__ p=this->p.data();\n\t\twhile(p[x]>=0){\n\
    \t\t\tconst int32_t px=p[x];\n\t\t\tif(p[px]>=0) p[x]=p[px];\n\t\t\tx=px;\n\t\t\
    }\n\t\twhile(p[y]>=0){\n\t\t\tconst int32_t py=p[y];\n\t\t\tif(p[py]>=0) p[y]=p[py];\n\
    \t\t\ty=py;\n\t\t}\n\t\treturn x==y;\n\t}\n\t[[gnu::always_inline]]\n\tinline\
    \ bool merge(int32_t x,int32_t y) noexcept{\n\t\tint32_t* const __restrict__ p=this->p.data();\n\
    \t\tfor(;;){\n\t\t\tconst int32_t px=p[x];\n\t\t\tif(px<0) break;\n\t\t\tconst\
    \ int32_t ppx=p[px];\n\t\t\tif(ppx<0){\n\t\t\t\tx=px;\n\t\t\t\tbreak;\n\t\t\t\
    }\n\t\t\tp[x]=ppx;\n\t\t\tx=ppx;\n\t\t}\n\t\tfor(;;){\n\t\t\tconst int32_t py=p[y];\n\
    \t\t\tif(py<0) break;\n\t\t\tconst int32_t ppy=p[py];\n\t\t\tif(ppy<0){\n\t\t\t\
    \ty=py;\n\t\t\t\tbreak;\n\t\t\t}\n\t\t\tp[y]=ppy;\n\t\t\ty=ppy;\n\t\t}\n\t\tif(x==y)\
    \ return false;\n\t\tif(p[x]>p[y]){\n\t\t\tconst int32_t t=x;\n\t\t\tx=y;\n\t\t\
    \ty=t;\n\t\t}\n\t\tp[x]+=p[y];\n\t\tp[y]=x;\n\t\treturn true;\n\t}\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/UnionFind.hpp
  requiredBy:
  - data-structure/UnionFind.hpp
  - daily/graph/KruskalForest.hpp
  - tests/daily.cpp
  - tests/standard_trees_undirected.cpp
  timestamp: '2026-12-14 19:41:11+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  - verify/verify-yosupo-ds/yosupo-unionfind.test.cpp
documentation_of: daily/data-structure/UnionFind.hpp
layout: document
title: UnionFind
---

## 概要

互いに素な集合を管理するデータ構造である。
要素は$0$以上`size`未満の整数で表す。

## 基本的な使い方

```cpp
#include <cstdint>
#include <vector>
using namespace std;

#include "daily/data-structure/UnionFind.hpp"

UnionFind uf(5);
uf.merge(0, 1);
uf.merge(1, 2);

bool connected = uf.same(0, 2);
```

このヘッダーは`vector`を修飾なしで用いるため、読み込み前に`<vector>`、`<cstdint>`、
`using namespace std;`が必要である。

## コンストラクタ

```cpp
explicit UnionFind(int n);
```

`n`個の要素を、それぞれ独立した集合として初期化する。

## merge

```cpp
bool merge(int32_t x, int32_t y) noexcept;
```

`x`を含む集合と`y`を含む集合をサイズの大きい側へ併合する。
新たに併合した場合は`true`、すでに同じ集合であった場合は`false`を返す。

## same

```cpp
bool same(int32_t x, int32_t y) noexcept;
```

`x`と`y`が同じ集合に属する場合に`true`を返す。
探索中に経路圧縮を行うため、オブジェクトの内部状態を変更する。

## 計算量

- 構築：$O(N)$
- `merge` / `same`：償却$O(\alpha(N))$
- メモリ：$O(N)$

$\alpha$は逆Ackermann関数である。
添字の範囲検査は行わない。`0 <= x, y < N`が前提となる。
