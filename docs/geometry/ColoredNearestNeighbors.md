---
title: 色を除外する最近点と異色最近点対
documentation_of: ../../daily/geometry/ColoredNearestNeighbors.hpp
---

## 問題

色ラベル付きの固定点集合に対して、指定色を除いた最近点を求める。また、色が異なる入力点の組のうち最も近い組を求める。

## API

- `ColoredNearestNeighbors(sites)`：`Site{point,color}` の列。座標の絶対値は $10^9$ 以下。色は任意の符号付き64ビット整数で、同じ座標の点も別々に数える。
- `nearest_other(point,excluded)`：指定色を除いた最近点。 `nearest_other(id)` は入力点の位置と色を使用する。どちらも `Neighbor{id,squared_distance}` を返す。
  IDは0始まり。範囲外のIDや点の座標は `std::out_of_range`。座標制約は登録点だけでなく照会点にも適用。
- `closest_pair()`：色の異なる入力点対と平方距離。距離が同じ場合は最近点では入力番号、点対では昇順にした入力番号の組が辞書順最小のものを返す。
- 条件を満たす点や組がなければ `nullopt`。距離計算は整数で、結果はユークリッド距離の2乗を表す `int64_t`。異色で同座標の点対は距離0になる。

~~~cpp
#include "daily/geometry/ColoredNearestNeighbors.hpp"
#include <cassert>
int main() {
    using C=eez::daily::ColoredNearestNeighbors;
    const C::Site sites[] = { { {0,0},1}, { {0,0},1}, { {1,0},2} };
    const C index(sites);
    const auto r=index.closest_pair();
    assert(r && r->first==0 && r->second==2 && r->squared_distance==1);
}
~~~

## 計算量

点数 $N$ に対し構築は平均 $O(N\log N)$、領域 $O(N)$。最近点探索は最悪 $O(N)$、全体の異色最近点対は最悪 $O(N^2)$。

平衡 k-d 木を作り、指定色しかない部分木と、外接矩形からの最短距離が十分大きい部分木を省く。訪問点数は点の分布と色分けに依存する。
