---
title: 昇順の相異なる整数座標の一点移動と衝突解消の総移動距離
documentation_of: ../../daily/algorithm/NarrowRoadPushSequence.hpp
---

整数の昇順に並ぶ相異なる点を保持する。指定点を目標座標に移し、衝突する隣接点を同方向に押し出して順序と相異性を保つ。全操作の総移動距離と最終座標を求める。

## API

`eez::daily::narrow_road_push_sequence(initial,moves)`

操作ごとの移動量（動いた全員の歩数の和）と最終位置を返す。 操作は {人の添字,目標座標}。添字は 0 始まり、座標は int。最終座標・操作費用は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、出力込み $O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NarrowRoadPushSequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=narrow_road_push_sequence({0,1,4},{ {0,3} }); assert((p.positions==std::vector<std::int64_t>{3,4,5}) && p.work[0]==7);
}
~~~

## 成立する理由

人 $i$ の位置から $i$ を引くと単調非減少列になる。右へ押すと指定位置以降の目標未満の連続部分を目標で埋め、左は対称となる。同じ値の区間をまとめて消せば、分割・生成された区間は全体で線形個しかない。

**関連問題：** [ABC371F](https://atcoder.jp/contests/abc371/tasks/abc371_f)
