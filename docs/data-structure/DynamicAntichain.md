---
title: 根付き森の動的最大重み反鎖 (DynamicMaximumWeightAntichain)
documentation_of: ../../daily/data-structure/DynamicAntichain.hpp
---

根付き森と頂点の点更新に対し、森全体または指定の部分木に含まれる反鎖の重みの最大合計を求める。
反鎖では祖先と子孫を同時に選べないが、兄弟や異なる木の頂点は同時に選べる。

たとえば、入れ子または互いに素な区間を包含関係の森に変換すると、
価値を更新しつつ、重ならない区間の最大価値を問い合わせられます。
交差する区間にはこの変換を使えません。

```cpp
#include "daily/data-structure/DynamicAntichain.hpp"

int main() {
    eez::daily::DynamicMaximumWeightAntichain d({-1, 0, 0, -1}, {5, 2, 4, -3});
    if (d.best_all() != 6) return 1;     // 子 1, 2 を選ぶ
    d.set_weight(1, -4);
    if (d.best_subtree(0) != 5) return 1; // 根 0 を選ぶ
    return d.best_subtree(3) != 0;       // 何も選ばない
}
```

## API

名前空間は `eez::daily` です。頂点 ID は 0 始まりです。

- `DynamicMaximumWeightAntichain(parents, weights)`:
  `parents` は `std::vector<int>`、`weights` は `std::vector<long long>`。
  `parents[v]` は頂点 `v` の親の ID で、根は `-1`。
  頂点を親から先に並べる必要はありません。
  配列長の不一致、不正な親 ID、閉路は `std::invalid_argument`。頂点数が `INT_MAX` を超える場合は `std::length_error`。
- `void set_weight(int v, long long w)`:
  頂点 `v` の重みを `w` に置き換えます。
- `long long best_subtree(int v) const`:
  `v` とその子孫の中だけで選ぶ場合の最大合計です。
- `long long best_all() const`:
  森全体での最大合計です。空の森は 0 です。

重みは負でも構いません。空集合を選べるので、答えは常に 0 以上です。
正の重みの総和は構築時および各更新後に `long long` の範囲内である必要があります。
この条件は実行時に検査しない。最大反鎖の重みだけではなく、選ばれない頂点も含めた正の重みの総和に対する上限。更新・部分木照会の範囲外の頂点はデバッグ時に `assert` するが、例外による検証はしない。
部分木照会はその部分木の外にある点を選ばず、森全体での最適な選択に条件を追加する照会ではない。
親子関係の更新や、選んだ頂点の復元には対応しません。

## 仕組みと計算量

頂点 `v` を選ぶと子孫は選べません。選ばなければ各子の部分木は独立です。
したがって部分木の答えは `max(weight[v], 子の答えの総和)` です。
葉の「子の答えの総和」は 0 です。

Heavy-Light 分解を使い、重い子の答えを受け取る関数
`f(x) = max(a, b + x)` を各頂点に持たせます。
`b` は軽い子の答えの総和で、`a = max(weight[v], b)` です。
同じ鎖の関数をセグメント木で合成します。
更新は鎖の先頭の答えが変わる場合だけ、その親に伝わります。

頂点数を N とします。C++20 で動作し、AVX2 は不要です。

| 操作 | 時間計算量 |
| --- | --- |
| 構築 | $O(N+1)$ |
| set_weight | $O(\log^2(N+1))$（$N\ge1$） |
| best_subtree | $O(\log(N+1))$（$N\ge1$） |
| best_all | O(1) |

保持領域は $O(N+1)$。空の森には有効な更新・部分木照会はない。
