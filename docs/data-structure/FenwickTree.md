---
title: Fenwick 木（1 点・区間加算と区間和）
documentation_of: ../../daily/data-structure/FenwickTree.hpp
---

## 与えられるもの

数列 $a$ と、要素または半開区間への加算、区間和の照会が与えられます。

## 求めるもの

照会ごとに、区間 $[l,r)$ の和 $\sum_{i=l}^{r-1}a_i$ を求めます。要素が非負なら、累積和が指定値に初めて届く位置も求められます。

## 制約（適用条件）

- 添字は $0$ 始まり、区間は半開区間です。空区間の和はゼロです。範囲外や逆順の端点は `std::out_of_range`。
- 加算は結合的かつ可換で、`T{}` はその単位元です。加減算、中間値、区間版の添字変換と乗算が `T` で正確に表せる必要があります。
- `lower_bound` だけは全要素が非負であることが必要です。

## API

- `FenwickTree<T>(n)` / `FenwickTree(a)`：長さ $n$ のゼロ列または既存の列 `a` で初期化。
- `add(i,x)`、`set(i,x)`、`get(i)`：点加算、代入、取得。
- `prefix_sum(r)`、`sum(l,r)`：接頭辞和、区間和。
- `lower_bound(x)`：$[0,i+1)$ の和が $x$ 以上になる最小の $i$。なければ `size()`、$x\le0$ なら `0`。
- `RangeFenwickTree<T>(n)` / `RangeFenwickTree(a)`：区間加算版。
  `add(l,r,x)`、`prefix_sum(r)`、`sum(l,r)`、`get(i)`、`size()` を提供します。
  `set` と `lower_bound` は点加算版のみです。

```cpp
#include "daily/data-structure/FenwickTree.hpp"
#include <cassert>
int main() {
    eez::daily::RangeFenwickTree<long long> a(5);
    a.add(1, 4, 3);
    a.add(2, 5, 2);
    assert(a.sum(0, 5) == 15 && a.get(2) == 5);
}
```

## 計算量

- 構築・領域：$O(N)$。区間版は木を二本保持します。
- 点・区間の更新、和、累積和の境界探索：各 $O(\log N)$（$N\le1$ では定数時間）。
