---
title: 直線上の重み付きKメディアン
documentation_of: ../../daily/optimization/WeightedLineKMedian.hpp
---

直線上の重み付き点列に対して、高々 $K$ 個の中心を選び、各点から最寄りの中心までの距離と重みの積の総和を最小にする。

## API

- `weighted_line_k_median(points,k)`：各点は `WeightedLinePoint{position,weight}`。
- `cost` に最小値、`centers` に最適な中心の座標、`cluster[i]` に入力点 $i$ を割り当てた中心の番号を返す。座標の同じ中心は許す。
- 空点列の費用は $0$、非空で $K=0$ なら `nullopt`。

## 制約（適用条件）

- 点数 $N\leq10^6$、座標の絶対値と非負重みの総和は $10^9$ 以下。
- 座標順の連続クラスタへ分ける。重み付き中央値を区間費用とし、Monge 性から分割統治DPを用いる。
- $K'=\min(K,N)$ として、時間 $O(K'N\log^2(N+1))$、空間 $O((K'+1)N)$。

検索例：一次元の最寄り施設配置、重み付きクラスタリング、weighted line k-median Monge DP.
