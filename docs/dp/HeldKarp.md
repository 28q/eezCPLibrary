---
title: ハミルトン路・巡回路の最小費用
documentation_of: ../../daily/dp/HeldKarp.hpp
---

非負の辺費用を持つ有向グラフと始点に対して、全頂点を1回ずつ通る最小費用の路、または始点に戻る最小費用の巡回路を求める。

## API

- `eez::daily::held_karp(cost,start,finish=-1,cycle=false)`：`cost[u][v]` が有向辺 $u\to v$ の費用。始点・終点は0始まり。`finish=-1` は終点自由。巡回路の場合は `cycle=true` とし、`finish=-1` を指定する。
- 戻り値の `cost` は最小費用、`path` は頂点列。巡回路では末尾にも始点を含む。扱える費用範囲内の該当経路がなければ `nullopt`。$N>1$ の路で終点に始点を指定しても `nullopt`。
- 頂点1個の場合、辺を使わず費用0とする。巡回路でも自己ループの有無や費用は見ず、頂点列には始点を2回並べる。

## 制約（適用条件）

- $1\leq N\leq22$。行列は正方、費用は非負。辺がなければ `LLONG_MAX`。`N=0`、$N>22$、負の費用、不正な行列寸法や端点には `invalid_argument`。
- 費用の合計が `LLONG_MAX` 以上の経路は候補外。経路なしの場合と、全候補の費用がこの上限以上の場合は区別しない。
- 時間 $O(N^2 2^N)$、空間 $O(N2^N)$。各状態に `long long` の費用と `signed char` の復元情報を持つ。通常の型サイズでは $N=22$ の表だけで約792 MiB となるため、頂点数上限まで使えるとは限らない。

## 使用例

~~~cpp
#include "daily/dp/HeldKarp.hpp"
#include <cassert>
int main() {
    const auto result = eez::daily::held_karp({ {0, 1, 9}, {9, 0, 2}, {4, 9, 0}}, 0, -1, true);
    assert(result && result->cost == 7);
    assert((result->path == std::vector<int>{0, 1, 2, 0}));
}
~~~
