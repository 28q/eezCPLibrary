---
title: 赤青の宝石をレベル別の固定規則で展開し、最低レベルの青個数を数える
documentation_of: ../../daily/algorithm/TwoColorJewelDescent.hpp
---

レベル $n>1$ の赤1個を、下の赤1個と同レベルの青 $X$ 個にする。青1個は下の赤1個と下の青 $Y$ 個になる。 所定レベルの赤または青を一個から開始したとき得られるレベル1の青の最大個数を返す。

## API

`two_color_jewel_descent(level,x,y)`。$1\le n\le10^6$、$X,Y$ は非負32ビット。開始色別に64ビットで結果を返し、そのいずれかが範囲外なら例外。

~~~cpp
#include "daily/algorithm/TwoColorJewelDescent.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_color_jewel_descent(3,2,3); assert(p.red==36 && p.blue==15);
}
~~~

## 正当性と計算量

非負個数で途中終了に利益はない。レベル1から開始する場合の収量は赤0・青1。上レベルの青の収量が $R+YB$、同レベルの赤は $R+X(R+YB)$ となるので、下レベルの二値から順に更新する。

時間 $O(n)$、空間 $O(1)$。
