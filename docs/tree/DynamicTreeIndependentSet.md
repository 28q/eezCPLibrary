---
title: 頂点重みを更新できる木の最大独立集合 (DynamicTreeIndependentSet)
documentation_of: ../../daily/tree/DynamicTreeIndependentSet.hpp
---

固定した木と各頂点の重みが与えられる。一点の重みを更新しながら、互いに隣接しない頂点集合の重みの最大値を求める。

## 問題例

頂点に利益があり、辺でつながる二頂点を同時に選べない。各更新後に、利益合計の最大値を答える。選ばないという選択もできる。

## API

- `DynamicTreeIndependentSet(values,edges,root=0)`: 固定した連結な無向木を構築する。重みは負でもよい。空の木は `root=0`・辺なしで構築でき、答えは 0。
- `set(v,x)`: 頂点 `v` の重みを `x` に置き換える。`maximum()` は現在の最大重み。頂点集合そのものは返さない。
- 重みの絶対値の合計は `LLONG_MAX` 以下。これを超える初期値や更新は `std::overflow_error`。更新に失敗しても前の状態を保つ。範囲外の更新頂点は `std::out_of_range`。

## 計算量

構築 $O(N)$、更新 $O(\log^2 N)$、取得 $O(1)$、領域 $O(N)$。
$N$ は頂点数。辺の追加・削除は扱いません。 C++20、AVX2 不要です。

各頂点を選ぶ場合と選ばない場合の DP を heavy chain 上の max-plus 行列にまとめる。一点更新の影響を鎖の根から次の鎖へ伝播させる。

```cpp
#include "daily/tree/DynamicTreeIndependentSet.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> weights{4,7,5};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        DynamicTreeIndependentSet a(weights,edges);
        assert(a.maximum() == 9);
        a.set(1,10);
        assert(a.maximum() == 10);
}
```
