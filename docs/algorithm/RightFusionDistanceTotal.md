---
title: 右隣への合体を繰り返す全順序の移動距離を合計する
documentation_of: ../../daily/algorithm/RightFusionDistanceTotal.hpp
---

直線上の相異なる座標が昇順に与えられる。右端以外の一点を現在の右隣まで動かして統合する操作を一つになるまで行う。全操作順の移動距離の総和を求める。

## API

`eez::daily::right_fusion_distance_total(x)`

答えは $10^9+7$ で割った値。全順序が等確率なら、期待値に $(N-1)!$ を掛けた量に等しい。 座標は狭義昇順、$N<10^9+7$。0 または 1 点の結果は 0。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightFusionDistanceTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(right_fusion_distance_total({0,2,5})==13);
}
~~~

## 成立する理由

初期点は右端を除き各一度消え、選択順は順列。$i$ 番目の点が $j$ 番目の隙間を越える条件は、$i,\ldots,j$ のうち $i$ が最後に消えること。これを隙間ごとに合計すると係数は調和和となる。

**関連問題：** [DWACON6th予選B](https://atcoder.jp/contests/dwacon6th-prelims/tasks/dwacon6th_prelims_b)
