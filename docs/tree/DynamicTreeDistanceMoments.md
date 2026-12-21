---
title: 頂点重みの更新と森の距離モーメント (DynamicTreeDistanceMoments)
documentation_of: ../../daily/tree/DynamicTreeDistanceMoments.hpp
---

頂点に重みを持つ無向森が与えられる。頂点重みを更新しながら、指定頂点から同じ連結成分への重み付き距離和と距離の二乗和を求める。

## 問題例

各地点の人口が増減するとき、候補地点ごとの人口で重み付けした距離和と二乗距離和を問い合わせる。

## API

- `DynamicTreeDistanceMoments<T>(n,edges,initial={})`: 固定された単位長の辺を持つ森。初期重み列が空なら全て 0、空でなければ頂点数と同じ長さが必要。
- `add_weight(v,delta)`・`set_weight(v,value)`: 頂点重みへの加算・代入。`weight(v)` は現在値。
- `query(v)` は同じ連結成分について、`weight`（重み総和）、`distance`（重み付き距離和）、`squared_distance`（重み付き二乗距離和）を返す。中心自身の重みは weight にだけ寄与し、他成分の重みは含めない。
- `T` は整数から構築でき、加減乗算できる環の値型。負の重みや素数法の `ModInt` も使える。
- 固定幅整数では中間値を含め、型に収まること。例えば set_weight が先に求める「新値−旧値」も範囲内でなければならない。検査なし。辺の追加・削除や、単位長でない辺は対象外。

空の森は構築できるが、有効な頂点はない。範囲外の頂点は std::out_of_range、初期重み列が空でなく長さが異なる場合や、自己ループ・平行辺・閉路を含む入力は `std::invalid_argument`。範囲外の辺端点も `std::out_of_range`。

## 計算量

構築・領域 $O(N\log N)$、加算・代入・問い合わせ $O(\log N)$、頂点重みの取得 $O(1)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数です。次数を指定して一括計算する静的版は `TreeDistanceMoments` を使います。 C++20、AVX2 不要です。

重心祖先ごとに重み・重み付き距離・二乗距離を集計する。問い合わせ元と同じ枝を引き、重心からの距離を二項展開して足し戻す。

```cpp
#include "daily/tree/DynamicTreeDistanceMoments.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    DynamicTreeDistanceMoments<long long> index(3, edges);
    index.set_weight(2, 3);
    const auto q = index.query(0);
    assert(q.weight == 3 && q.distance == 6 && q.squared_distance == 12);
}
```
