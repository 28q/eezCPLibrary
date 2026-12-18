---
title: 頂点を固定した森の最大重み独立集合
documentation_of: ../../daily/tree/TreeIndependentSetSensitivity.hpp
---

頂点重み付きの森に対して、固定なし、または指定した一頂点を選ぶ・選ばない条件の下で、最大重み独立集合を求める。

隣接する二頂点は同時に選ばない。頂点重みは負でもよい。固定しないときは空集合を許す。固定は照会ごとに独立で、前の固定は引き継ぎません。
重みの中間和が符号付き 64 ビットに収まらなければ、最終的な答えが表せる場合でも `std::overflow_error`。絶対値の総和に上限を課す方式ではありません。

## 問題例

隣り合う部署を同時に選べない組織図に対し、指定部署を必ず採用または除外したときの最大評価と採用部署を求める。

## API

`TreeIndependentSetSensitivity(weight, edges)` を構築する。自己ループ・多重辺を含む閉路は `std::invalid_argument`。範囲外の辺端点・固定頂点は `std::out_of_range`。
- `optimum()`: 固定なしの最適値。
- `pinned_value(v,included)`: 頂点の選択状態を一つ固定した最適値。
- `witness(pin)`：`{weight, vertices}` で対応する最適値と頂点集合を返します。固定を渡す場合は `pair<int,bool>{v,included}`。
  最適解を一つ返し、頂点列の番号順は保証しません。固定を省略すれば空の森からも費用 $0$ の空集合が得られます。

## 計算量

構築時間・領域 $O(N)$、最適値の照会は $O(1)$、集合の復元は $O(N)$。選ぶ・選ばないの二状態の全根 DP を作り、必要な固定を根に向かって伝播してから残りの選択を復元する。

```cpp
#include "daily/tree/TreeIndependentSetSensitivity.hpp"
int main() {
    std::vector<std::int64_t> w={5,2,6};
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    eez::daily::TreeIndependentSetSensitivity a(w,e);
    return !(a.optimum()==11 && a.pinned_value(1,true)==2 && a.witness(std::pair{1,true}).weight==2);
}
```
