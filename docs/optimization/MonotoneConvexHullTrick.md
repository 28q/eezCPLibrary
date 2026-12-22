---
title: 単調な直線追加と最小値
documentation_of: ../../daily/optimization/MonotoneConvexHullTrick.hpp
---

傾きの非増加順での直線追加と、座標の非減少順での照会に対して、指定座標での最小値と、その値を取る直線の追加番号を求める。

## API

- `eez::daily::MonotoneConvexHullTrick hull`：直線のない状態から始める。
- `add(a,b)`：直線 $y=ax+b$ を追加し、0始まりの追加番号を返す。傾きが同じ場合も追加できる。最小値を取らないため内部から省かれる直線にも番号を割り当てる。
- `query(x)`：`value` が最小値、`id` が直線番号。複数の直線が最小なら最も早く追加したものを返す。空なら `nullopt` だが、その照会点は以後の照会順の制約に含まれる。
- 追加・照会は任意に交互に行えるが、操作の種類ごとの単調性は守る。一般の傾き順・照会順や任意の直線削除には対応しない。

## 制約（適用条件）

- $$\lvert a\rvert,\lvert b\rvert,\lvert x\rvert\le10^9$$。範囲や単調性に違反すると `invalid_argument`。有効な入力では符号付き64ビット整数による厳密判定。
- 各操作は償却 $O(1)$ 時間、現時点までの追加数を $N$ として $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/optimization/MonotoneConvexHullTrick.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    MonotoneConvexHullTrick hull;
    assert(!hull.query(-1));
    const auto first = hull.add(2, 0);
    hull.add(2, 1);
    const auto third = hull.add(1, 1);
    assert(third == 2 && hull.query(1)->id == first);
    assert(hull.query(2)->id == third && hull.query(2)->value == 3);
}
~~~
