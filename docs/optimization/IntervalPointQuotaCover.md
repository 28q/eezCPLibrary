---
title: 区間ごとの最低点数を満たす最小整数点集合
documentation_of: ../../daily/optimization/IntervalPointQuotaCover.hpp
---

整数端点の半開区間と各区間に必要な最低点数が与えられる。各条件を満たすように相異なる整数点を選び、選ぶ点数を最小にする。

## API

- `interval_point_quota_cover(quotas)`： `IntervalPointQuota{left,right,minimum}` は $[l,r)$ に少なくとも指定個数を要求する。
- `count` が最小点数、`ranges` が選んだ点集合を表す半開区間列。区間を展開せずに結果を取得できる。条件が実現できなければ `nullopt`。

## 制約（適用条件）

- 端点は符号付き64ビット全域、個数は符号なし64ビット。逆転した区間は例外。
- 右端が早い条件から、必要な分だけ未選択の右端側の点を追加する。端点圧縮と Fenwick 木で選択数を保持する。条件数 $N$ に対し時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：各区間に最低K個の点を置く、区間刺しに複数点の下限制約、interval point quota stabbing cover.
