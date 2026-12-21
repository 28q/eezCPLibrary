---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_persistent_statistics.cpp
    title: tests/daily_sparse_persistent_statistics.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentUnionFind.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PersistentUnionFind\
    \ {\n    using Index = std::uint32_t;\n    struct Node { Index child[2]{}; int\
    \ value = -1; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Index>\
    \ roots_{0};\n    int n_;\n\n    void vertex(int x) const {\n        if (x < 0\
    \ || x >= n_) throw std::out_of_range(\"PersistentUnionFind vertex\");\n    }\n\
    \    int read(Index p, int x) const {\n        int l = 0, r = n_;\n        while\
    \ (p && r - l > 1) {\n            int m = l + (r - l) / 2;\n            if (x\
    \ < m) { p = nodes_[p].child[0]; r = m; }\n            else { p = nodes_[p].child[1];\
    \ l = m; }\n        }\n        return nodes_[p].value;\n    }\n    Index write(Index\
    \ p, int l, int r, int x, int value) {\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      Node next = nodes_[p];\n        if (r - l == 1) next.value = value;\n \
    \       else {\n            int m = l + (r - l) / 2;\n            if (x < m) next.child[0]\
    \ = write(next.child[0], l, m, x, value);\n            else next.child[1] = write(next.child[1],\
    \ m, r, x, value);\n        }\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      nodes_.push_back(next);\n        return static_cast<Index>(nodes_.size()\
    \ - 1);\n    }\n    int root_in(Index p, int x) const {\n        int a;\n    \
    \    while ((a = read(p, x)) >= 0) x = a;\n        return x;\n    }\n\npublic:\n\
    \    using Version = std::size_t;\n    explicit PersistentUnionFind(int n) : n_(n)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"PersistentUnionFind size\"\
    );\n    }\n    int size() const { return n_; }\n    Version versions() const {\
    \ return roots_.size(); }\n    int leader(Version v, int x) const {\n        vertex(x);\n\
    \        return root_in(roots_.at(v), x);\n    }\n    bool same(Version v, int\
    \ x, int y) const { return leader(v, x) == leader(v, y); }\n    int component_size(Version\
    \ v, int x) const {\n        vertex(x);\n        auto p = roots_.at(v);\n    \
    \    return -read(p, root_in(p, x));\n    }\n    Version unite(Version v, int\
    \ x, int y) {\n        vertex(x); vertex(y);\n        auto p = roots_.at(v);\n\
    \        x = root_in(p, x); y = root_in(p, y);\n        if (x != y) {\n      \
    \      int sx = read(p, x), sy = read(p, y);\n            if (sx > sy) std::swap(x,\
    \ y);\n            p = write(p, 0, n_, x, sx + sy);\n            p = write(p,\
    \ 0, n_, y, x);\n        }\n        roots_.push_back(p);\n        return roots_.size()\
    \ - 1;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentUnionFind.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PersistentUnionFind\
    \ {\n    using Index = std::uint32_t;\n    struct Node { Index child[2]{}; int\
    \ value = -1; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Index>\
    \ roots_{0};\n    int n_;\n\n    void vertex(int x) const {\n        if (x < 0\
    \ || x >= n_) throw std::out_of_range(\"PersistentUnionFind vertex\");\n    }\n\
    \    int read(Index p, int x) const {\n        int l = 0, r = n_;\n        while\
    \ (p && r - l > 1) {\n            int m = l + (r - l) / 2;\n            if (x\
    \ < m) { p = nodes_[p].child[0]; r = m; }\n            else { p = nodes_[p].child[1];\
    \ l = m; }\n        }\n        return nodes_[p].value;\n    }\n    Index write(Index\
    \ p, int l, int r, int x, int value) {\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      Node next = nodes_[p];\n        if (r - l == 1) next.value = value;\n \
    \       else {\n            int m = l + (r - l) / 2;\n            if (x < m) next.child[0]\
    \ = write(next.child[0], l, m, x, value);\n            else next.child[1] = write(next.child[1],\
    \ m, r, x, value);\n        }\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      nodes_.push_back(next);\n        return static_cast<Index>(nodes_.size()\
    \ - 1);\n    }\n    int root_in(Index p, int x) const {\n        int a;\n    \
    \    while ((a = read(p, x)) >= 0) x = a;\n        return x;\n    }\n\npublic:\n\
    \    using Version = std::size_t;\n    explicit PersistentUnionFind(int n) : n_(n)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"PersistentUnionFind size\"\
    );\n    }\n    int size() const { return n_; }\n    Version versions() const {\
    \ return roots_.size(); }\n    int leader(Version v, int x) const {\n        vertex(x);\n\
    \        return root_in(roots_.at(v), x);\n    }\n    bool same(Version v, int\
    \ x, int y) const { return leader(v, x) == leader(v, y); }\n    int component_size(Version\
    \ v, int x) const {\n        vertex(x);\n        auto p = roots_.at(v);\n    \
    \    return -read(p, root_in(p, x));\n    }\n    Version unite(Version v, int\
    \ x, int y) {\n        vertex(x); vertex(y);\n        auto p = roots_.at(v);\n\
    \        x = root_in(p, x); y = root_in(p, y);\n        if (x != y) {\n      \
    \      int sx = read(p, x), sy = read(p, y);\n            if (sx > sy) std::swap(x,\
    \ y);\n            p = write(p, 0, n_, x, sx + sy);\n            p = write(p,\
    \ 0, n_, y, x);\n        }\n        roots_.push_back(p);\n        return roots_.size()\
    \ - 1;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentUnionFind.hpp
  requiredBy:
  - tests/daily_sparse_persistent_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
documentation_of: daily/data-structure/PersistentUnionFind.hpp
layout: document
title: "\u5B8C\u5168\u6C38\u7D9A Union-Find\uFF08\u5206\u5C90\u3067\u304D\u308B\u9023\
  \u7D50\u6027\uFF09"
---

頂点だけからなる初期グラフと、過去の版を指定する操作が与えられる。各版への辺追加で新しい版を作り、指定版での連結性・連結成分の大きさを求める。

## API

- `PersistentUnionFind(n)`：頂点 $0,\ldots,N-1$ を持つ初期状態。初期版は $0$。
- `unite(v,x,y)`：版 $v$ に無向辺 $(x,y)$ を追加した版の番号を返す。連結済みでも新しい版番号を発行する。
- `leader(v,x)` / `same(v,x,y)` / `component_size(v,x)`：版 $v$ の代表・連結性・成分サイズ。
- `versions()`：初期版を含む版数。版番号は発行順の連続整数。`size()` は全頂点数。
- 負の頂点数は `std::invalid_argument`。版・頂点が範囲外なら `std::out_of_range`。追加ノードの添字が `uint32_t` の範囲を超える場合は `std::length_error`。空グラフも作れますが頂点照会や併合はできません。

経路圧縮は行わず、成分サイズの小さい根を大きい根につなぐ。
版ごとの親配列は永続セグメント木で共有します。任意の旧版を照会でき、そこから追加で分岐しても他の版は変わりません。
単に直前の操作を取り消す用途には `RollbackUnionFind` が使えます。

## 計算量

$N\ge 2$ で、照会は最悪 $O(\log^2 N)$、版作成は償却 $O(\log^2 N)$。$N=1$ ではそれぞれ定数時間（版作成は償却）。
異なる成分をつないだ場合は $O(\log N)$ 個のノードを追加します。連結済みの場合にも、版ごとに根を一つ記録します。
初期状態の構築・領域は $O(1)$。
$U$ 回の版作成のうち $S$ 回が異なる成分の併合であれば、保持領域は $O(U+S\log N)$（$N\ge2$、$U=0$ なら定数領域）。
