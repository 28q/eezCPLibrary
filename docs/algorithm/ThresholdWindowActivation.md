---
title: 1の個数が閾値以上の固定長区間への一括代入1による列変換
documentation_of: ../../daily/algorithm/ThresholdWindowActivation.hpp
---

長さ K の窓に T 個以上の 1 があれば全て 1 にできる。指定された二値列へ到達する手順を求める。 合法な窓の始点列。最短手数の保証なし。

## API

`eez::daily::threshold_window_activation(p,q,k,threshold)`

K>0、0≤T≤K。既存の 1 は消せない。目標の 0 をまたぐ窓は使えない。長さ違い・不能・入力不正は `std::nullopt`。N≤INT_MAX/4。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdWindowActivation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0,0,0},q(5,1);
    auto a=threshold_window_activation(p,q,3,1);
    assert(a && !a->empty());
}
~~~

## 成立する理由

目標 1 だけからなる窓を点けると、他の窓が使えなくなることはない。合法な窓を処理し続けた閉包に目標が含まれるかで必要十分。新しく点いた位置に重なる窓の始点は連続区間なので、遅延セグメント木に窓内点灯数を持ち、範囲への +1 と最大値で次の窓を探す。既に点けたセルや処理した窓を再走査しない。
