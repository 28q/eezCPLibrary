---
title: すべての軸平行矩形と交わる直線
documentation_of: ../../daily/geometry/RectangleLineTransversal.hpp
---

## 問題

軸平行な閉矩形の集合に対して、すべての矩形と交わる1本の直線を求める。
境界の一点だけに触れる場合も交わるとみなす。

## API

- `eez::daily::rectangle_line_transversal(boxes)`：`TransversalRectangle{low,high}` の列を渡す。端を含み、幅0・高さ0も許す。
- 解があれば `RectangleTransversalLine{a,b,c}` を返す。直線の式は $ax+by+c=0$。係数は符号付き64ビット整数で、$$\gcd(\lvert a\rvert,\lvert b\rvert,\lvert c\rvert)=1$$。垂直線なら $$a=1,b=0$$、それ以外なら $$b>0$$。
- 直線が存在しなければ `std::nullopt`。空入力には $y=0$、空でなく全矩形の $x$ 区間が交わるなら、その共通区間の左端を通る垂直線を返す。解が複数あるときの選択順は未規定。
- 各座標は $[-10^9,10^9]$。範囲外または上下限が逆なら `std::invalid_argument`。浮動小数の許容誤差は使わない。

~~~cpp
#include "daily/geometry/RectangleLineTransversal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const TransversalRectangle points[]{ { {0,0}, {0,0} }, { {2,1}, {2,1} } };
    const auto line=rectangle_line_transversal(points);
    assert(line && line->a==-1 && line->b==2 && line->c==0);
}
~~~

## 計算量

垂直線は各矩形の $x$ 区間の共通部分で判定する。
それ以外を $y=mx+d$ とし、傾きの符号ごとに、矩形を横切る切片 $d$ の下限・上限を区分線形な包絡線で管理する。
下限が上限以下となる傾きを走査で求める。

矩形数 $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。
