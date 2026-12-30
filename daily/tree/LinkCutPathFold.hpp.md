---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/pancake_prefix_rearrangement.cpp
    title: benchmarks/pancake_prefix_rearrangement.cpp
  - icon: ':warning:'
    path: daily/algorithm/OrderedTrainCouplingYard.hpp
    title: "\u9023\u7D50\u5217\u306E\u672B\u5C3E\u30FB\u5148\u982D\u9023\u7D50\u3068\
      \u96A3\u63A5\u7B87\u6240\u5206\u5272\u30FB\u6240\u5C5E\u5217\u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/PancakePrefixRearrangement.hpp
    title: "\u63A5\u982D\u8F9E\u306E\u53CD\u8EE2\u3060\u3051\u3067 2 \u5217\u3092\u4E00\
      \u81F4\u3055\u305B\u308B\u624B\u9806"
  - icon: ':warning:'
    path: tests/daily_link_cut_path_fold.cpp
    title: tests/daily_link_cut_path_fold.cpp
  - icon: ':warning:'
    path: tests/daily_pancake_prefix_rearrangement.cpp
    title: tests/daily_pancake_prefix_rearrangement.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/LinkCutPathFold.hpp
  bundledCode: "#line 2 \"daily/tree/LinkCutPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The represented graph is an undirected forest.\
    \ Op combines the left word\n// with the right word and is associative with the\
    \ supplied identity.\ntemplate<class T,class Op>\nclass LinkCutPathFold {\n  \
    \  struct Node {\n        T value,forward,backward;\n        int child[2]{},parent\
    \ = 0,size = 1;\n        bool reversed = false;\n    };\n    Op op;\n    std::vector<Node>\
    \ node;\n    std::vector<int> stack;\n\n    int id(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= node.size()-1)\n            throw std::out_of_range(\"\
    link-cut vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        auto&\
    \ v = node[x];\n        const auto& l = node[v.child[0]];\n        const auto&\
    \ r = node[v.child[1]];\n        v.size = 1+l.size+r.size;\n        v.forward\
    \ = op(op(l.forward,v.value),r.forward);\n        v.backward = op(op(r.backward,v.value),l.backward);\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n\
    \        std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/LinkCutPathFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// The represented graph is an undirected forest. Op combines\
    \ the left word\n// with the right word and is associative with the supplied identity.\n\
    template<class T,class Op>\nclass LinkCutPathFold {\n    struct Node {\n     \
    \   T value,forward,backward;\n        int child[2]{},parent = 0,size = 1;\n \
    \       bool reversed = false;\n    };\n    Op op;\n    std::vector<Node> node;\n\
    \    std::vector<int> stack;\n\n    int id(int v) const {\n        if (v < 0 ||\
    \ static_cast<std::size_t>(v) >= node.size()-1)\n            throw std::out_of_range(\"\
    link-cut vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        auto&\
    \ v = node[x];\n        const auto& l = node[v.child[0]];\n        const auto&\
    \ r = node[v.child[1]];\n        v.size = 1+l.size+r.size;\n        v.forward\
    \ = op(op(l.forward,v.value),r.forward);\n        v.backward = op(op(r.backward,v.value),l.backward);\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n\
    \        std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/LinkCutPathFold.hpp
  requiredBy:
  - benchmarks/pancake_prefix_rearrangement.cpp
  - daily/algorithm/PancakePrefixRearrangement.hpp
  - daily/algorithm/OrderedTrainCouplingYard.hpp
  - tests/daily_pancake_prefix_rearrangement.cpp
  - tests/daily_link_cut_path_fold.cpp
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/LinkCutPathFold.hpp
layout: document
title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\u306E\
  \u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
---

各頂点に値を持つ無向森が与えられる。閉路を作らない辺追加、既存辺の削除、頂点値の変更の間に、二頂点間のパスの値を順に合成した結果を求める。

## 問題例

木に辺の付け替えがあり、頂点の一次関数をパスに沿って出発点から順に合成する。[Library Checker: Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) の形式。

## API

- `LinkCutPathFold<T,Op>(values,identity,op)`: 初期状態で全頂点は孤立。初期の辺は `link` で追加する。`size()` は頂点数。`op(x,y)` は `x` の後に `y` を並べた集約で、結合則と単位元を満たすこと。
- `link(u,v)` は別成分なら辺を追加、`cut(u,v)` は直接つながる辺を削除。変更した場合は真、条件を満たさなければ偽。`connected(u,v)` は同成分判定。
- `set(v,x)` は頂点値を置き換える。`fold(u,v)` は `u` から `v` への順、`path_size(u,v)` は端点を含む頂点数、`kth_on_path(u,v,k)` は 0 始まりの頂点。三つのパス照会は非連結なら `nullopt`。`kth_on_path` は負の順位やパスの頂点数以上でも `nullopt`。範囲外の頂点 ID は各操作で `std::out_of_range`。
- クエリも内部の補助木を変更する。辺値を扱う場合は、初期化時に値付きの中継頂点を用意し、辺を二つのリンクで表す。頂点数を後から増やす API はない。

## 計算量

初期化・領域 $O(N)$、各木操作は償却 $O(\log N)$。空の森の初期化・領域は定数。有効な同一頂点同士の link・cut・connected と、負順位の kth は定数時間。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数。集約演算と値のコピーが定数時間の場合の償却計算量です。 C++20、AVX2 不要です。

link-cut tree の各補助木でパスの正順・逆順の集約を保持する。パスの向きを反転するときには二つの集約値も交換する。

```cpp
#include "daily/tree/LinkCutPathFold.hpp"
#include <cassert>
#include <string>

int main() {
    using namespace eez::daily;
        const std::vector<std::string> labels{"a","b","c"};
        auto cat = [](const std::string& a,const std::string& b) { return a+b; };
        LinkCutPathFold<std::string,decltype(cat)> x(labels,"",cat);
        assert(x.link(0,1) && x.link(1,2));
        assert(x.fold(2,0) == "cba" && x.kth_on_path(2,0,1) == 1);
        assert(x.cut(1,2) && !x.fold(0,2));
}
```
