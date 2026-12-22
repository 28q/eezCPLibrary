---
title: 重み付き非交差マッチング
documentation_of: ../../daily/dp/WeightedNoncrossingMatching.hpp
---

## 問題

順序付きの点列と、許可された組の重みが与えられる。各点を高々1回使い、弧が交差しないマッチングの重み和を最適化する。交差は $$i<k<j<l$$ を満たす2組 $$(i,j),(k,l)$$ のことで、弧の入れ子は許す。

## API

`weighted_noncrossing_matching<T>(n,weight,perfect[,zero,better])`

`weight(i,j)` は0始まりの $$i<j$$ に `std::optional<T>` を返す。空なら組を禁止する。完全マッチングで点数が奇数の場合を除き、全ての候補組を一度ずつ照会する。
`perfect=true` はすべての点を使用する。偽なら未使用点を許す。解がないときは `std::nullopt`。あれば `cost` と、左端添字の昇順の組 `pairs` を返す。完全マッチングの点数0は費用 `zero` の空解。未使用を許す場合は、どの点も使わない空解も候補。
既定は最小化。`zero` は加法単位元。最大化には `std::greater<T>` を渡せる。比較は同じ値の加算で順序を保つものを使い、中間値が表せる型を選ぶ。

[競プロ典型90問 019: Pick Two](https://atcoder.jp/contests/typical90/tasks/typical90_s) は完全マッチングの具体例。

## 計算量

時間 $$O(n^3)$$、領域 $$O(n^2)$$。別途、$$n(n-1)/2$$ 回の重み取得。奇数点の完全マッチングは重みを取得せず定数時間。

## 使用例

~~~cpp
#include "daily/dp/WeightedNoncrossingMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto p=eez::daily::weighted_noncrossing_matching<long long>(4,[](auto i,auto j) {
        return std::optional<long long>((i+j==3)?0:5);
    },true).value();
    assert(p.cost==0 && p.pairs.size()==2);
}
~~~
