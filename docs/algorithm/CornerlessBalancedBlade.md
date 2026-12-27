---
title: 四隅を取り除いて重心が幾何中心に重なる最大正方形
documentation_of: ../../daily/algorithm/CornerlessBalancedBlade.hpp
---

非負の質量の格子から辺長3以上の正方形を切り出し、四隅のセルを取り除く。残した質量の両軸の一次モーメントが幾何中心で0となる最大辺長と位置を求める。

## API

`cornerless_balanced_blade(weights)`。全セルに加わる一様な質量は中心対称なので省いてよい。質量0だけもモーメント条件を満たす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerlessBalancedBlade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=cornerless_balanced_blade({{0,1,0},{1,7,1},{0,1,0}}); assert(b && b->first==3);
}
~~~
{% endraw %}

## 正当性

質量と座標重み付き質量の3つの累積和で矩形の質量・一次モーメントを取得する。四隅の寄与を引き、2倍したモーメントを中心座標の2倍と質量の積に照合する。辺長降順の最初の成立例が最大。

## 計算量・制約

時間 $O(HW\min(H,W))$、空間 $O(HW)$。各辺1000以下、各質量0から $10^6$。
