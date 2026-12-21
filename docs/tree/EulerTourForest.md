---
title: 辺の変更に対応する森の部分木加算・総和 (EulerTourForest)
documentation_of: ../../daily/tree/EulerTourForest.hpp
---

頂点に値を持つ無向森が与えられる。辺の追加・削除の間に、連結成分全体や指定辺の片側の連結部分について、一括加算と総和の取得を行う。

## 問題例

木の辺を付け替えながら、親に向かう辺を一つ指定し、その辺から離れる側の全頂点に値を足したり、その総和を求めたりする。[Library Checker: Dynamic Tree Subtree Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum) の形式。

## API

- `EulerTourForest<T>(values,seed)`: 頂点値だけ渡し、初期状態では全頂点が孤立。乱択シードは省略可。`T{}` は加算の単位元とし、値の加算は結合的・可換とし、`delta * count` で同じ値の `count` 回分の和を定義する。最大頂点数は `INT_MAX / 3`。
- `link(u,v)` は別成分なら辺を追加し、自己ループや閉路を作る辺は追加しない。`cut(u,v)` は直接つながる既存辺を削除する。どちらも変更できなければ偽。頂点番号が範囲外なら `std::out_of_range`。`connected(u,v)` で連結判定。
- `component(v)` は成分の `size,sum`。`add_component(v,delta)` は成分全体に加算、`set(v,x)` は頂点値の置換。
- `subtree(v,parent)` は辺 `v-parent` を除いた `v` 側の `size,sum`、`add_subtree(v,parent,delta)` は同じ範囲の加算。`subtree` も内部でツアーを分割・再結合するため非 const。辺がなければそれぞれ `nullopt` と偽を返す。

## 計算量

初期化 $O(N)$、各操作の期待時間 $O(\log N)$、領域 $O(N)$。乱択木が偏ると一操作の最悪時間は $O(N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数。値の演算は定数時間でオーバーフローしないことが前提です。 C++20、AVX2 不要です。

森をオイラーツアー列の集合として持つ。各辺の二つの向きを表す位置の間に片側の成分が並ぶため、列の分割・結合と遅延加算で処理できる。

```cpp
#include "daily/tree/EulerTourForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{2,3,5};
        EulerTourForest<long long> f(values,1);
        assert(f.link(0,1) && f.link(1,2));
        assert(f.subtree(1,0)->sum == 8);
        f.add_subtree(1,0,4);
        assert(f.component(2).sum == 18);
        assert(f.cut(1,2) && f.component(2).sum == 9);
}
```
