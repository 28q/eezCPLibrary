---
title: 候補長方形から K 個の同サイズ軸平行正方形を切り出す最大辺長
documentation_of: ../../daily/algorithm/CongruentSquareSheetChoice.hpp
---

候補の長方形原紙から1枚を選び、同じ向きで辺が紙に平行な正方形をK個、重ならずに切り出す。達成可能な最大辺長が最大の原紙と行列配置を求める。

## API

`congruent_square_sheet_choice(sheets,k)`。空候補・0枚は不可。同値は最初の原紙。寸法とKは1..100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CongruentSquareSheetChoice.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto q=congruent_square_sheet_choice({{10,20},{40,8}},4);assert(q.sheet==1&&q.num==8*q.den);
}
~~~
{% endraw %}

## 正当性

辺sの正方形は最大 floor(W/s)×floor(H/s) 個。左下座標を幅s・高さsの箱に分類すると同じ箱の2枚は重なる（等号境界は半開）。したがって格子配置が最適。列数を1..Kで試し、必要行数を切り上げる。

## 計算量・制約

原紙数 $N$ について時間 $O(NK)$、空間 $O(1)$。
