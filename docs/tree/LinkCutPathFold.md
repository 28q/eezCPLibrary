---
title: 辺の追加・削除ができる森のパス集約 (LinkCutPathFold)
documentation_of: ../../daily/tree/LinkCutPathFold.hpp
---

各頂点に値を持つ無向森が与えられる。閉路を作らない辺追加、既存辺の削除、頂点値の変更の間に、二頂点間のパスの値を順に合成した結果を求める。

## 問題例

木に辺の付け替えがあり、頂点の一次関数をパスに沿って出発点から順に合成する。[Library Checker: Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) の形式。

## API

- `LinkCutPathFold<T,Op>(values,identity,op)`: 初期状態で全頂点は孤立。`op(x,y)` は `x` の後に `y` を並べた集約で、結合則と単位元を満たすこと。
- `link(u,v)` は別成分なら辺を追加、`cut(u,v)` は直接つながる辺を削除。変更した場合は真、条件を満たさなければ偽。`connected(u,v)` は同成分判定。
- `set(v,x)` は頂点値を置き換える。`fold(u,v)` は `u` から `v` への順、`path_size(u,v)` は端点を含む頂点数、`kth_on_path(u,v,k)` は 0 始まりの頂点。非連結または順位範囲外なら `nullopt`。
- クエリも内部の補助木を変更する。辺の値を扱いたい場合は、その辺を値付きの中継頂点で表せる。

## 計算量

初期化 $O(N)$、各操作 $O(\log(N+2))$、領域 $O(N)$。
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
