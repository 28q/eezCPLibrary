---
title: 同一移動列を K 回連結した軌跡が全頂点を覆う単位正方形数
documentation_of: ../../daily/algorithm/RepeatedPatrolUnitSquares.hpp
---

東西南北の移動列を K 回、前の終点から続ける。始点を含めて訪れた点で四頂点が全て覆われる単位正方形を、重複なく数える。

## API

`repeated_patrol_unit_squares(moves,k)`。N,S,E,Wからなる長さ100万以下の列。全歩数に符号付き64ビットで400万の余裕が必要。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatedPatrolUnitSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(repeated_patrol_unit_squares("ENW",3)==3);
}
~~~
{% endraw %}

## 正当性

一日の変位が非零なら、各点を変位で平行移動して得る点列の代表と整数回数に一意分解できる。一日分の訪問点が K 日にわたって覆う回数は連続区間。同じ点列で区間を合併し、四頂点の点列をその回数のずれで補正して共通区間長を数える。変位ゼロでは一日だけ調べればよい。

## 計算量・制約

一日の歩数 $N$ として時間 $O(N\log(N+1))$、空間 $O(N)$。各区間列は四隅それぞれで高々一回の走査。
