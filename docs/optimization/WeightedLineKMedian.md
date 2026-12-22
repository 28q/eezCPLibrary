---
title: 直線上の重み付きKメディアン
documentation_of: ../../daily/optimization/WeightedLineKMedian.hpp
---

直線上の重み付き点列に対して、高々 $K$ 個の中心を選び、各点から最寄りの中心までの距離と重みの積の総和を最小にする。

## API

- `weighted_line_k_median(points,k)`：各点は `WeightedLinePoint{position,weight}`。
- `cost` に最小値、`centers` に最適な中心の座標、`cluster[i]` に入力点 $i$ を割り当てた中心の番号を返す。中心は座標の昇順で、同じ座標も許す。`cluster` は0始まりで、並べ替え前の入力順。
  設置する中心数は $\min(K,N)$ 個。重み0の点もいずれかのクラスタに含め、クラスタの割当そのものは距離最小の中心を選ぶ規約ではない。
- 空点列の費用は $0$、非空で $K=0$ なら `nullopt`。

## 使用例

3点を1個の施設で担当する。重み付き中央値の座標3に置くと、距離の重み付き和は10。

~~~cpp
#include "daily/optimization/WeightedLineKMedian.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedLinePoint points[]{ {0,1}, {3,3}, {10,1}};
    const auto r = weighted_line_k_median(points, 1);
    assert(r && r->cost == 10 && r->centers[0] == 3);
}
~~~

## 制約（適用条件）

- 非空かつ $K>0$ で $N>10^6$ なら `std::length_error`。座標の絶対値が $10^9$ を超える場合、負の重み、または重みの総和が $10^9$ を超える場合は `std::out_of_range`。
- 座標順の連続クラスタへ分ける。重み付き中央値を区間費用とし、Monge 性から分割統治DPを用いる。
- $$K'=\min(K,N)$$ として、$N\ge2$、$$1\le K'<N$$ では時間 $$O(K'N\log^2 N)$$、領域 $$O(K'N)$$。$$K'=N$$ のときは整列だけで時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ または $K=0$ は定数。

検索例：一次元の最寄り施設配置、重み付きクラスタリング、weighted line k-median Monge DP.
