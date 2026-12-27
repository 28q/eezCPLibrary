---
title: 三次元レンガを沈降させて直接支持と安全な取り除きを求める
documentation_of: ../../daily/algorithm/StackedBrickSupports.hpp
---

整列した軸平行な整数直方体のレンガは、地面z=0と他のレンガを通り抜けず真下に落ちる。安定後の高さ、直接支えるレンガの集合、どの一個なら残りが一つも動かないかを求める。

## API

`stacked_brick_supports(bricks)`。各入力は{x1,y1,z1,x2,y2,z2}、整数セル両端を含みz>0。もとの体積の重なりは禁止され検査される。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedBrickSupports.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=stacked_brick_supports({{0,0,1,0,0,1},{0,0,3,0,0,3}}); assert(p.bottom[1]==2 && p.safe==std::vector<int>{1});
}
~~~
{% endraw %}

## 正当性

底の初期高さ順に落とす。同じ水平投影を持つ以前のレンガのうち、安定した最高天井の一段上が新しい底であり、その高さにあるすべてが直接の支持元。あるレンガが他の単独支持元になっていない場合だけ、抜いても最初の落下が起きない。

## 計算量・制約

レンガ数 $N$ に対し時間 $O(N^2)$、支持関係の出力を含む空間 $O(N^2)$。座標体積を展開しない。
