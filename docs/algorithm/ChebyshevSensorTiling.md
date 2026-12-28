---
title: チェビシェフ距離Kのセンサーで格子を覆う最少配置を求める
documentation_of: ../../daily/algorithm/ChebyshevSensorTiling.hpp
---

長方形格子の任意のセルにセンサーを置き、行差・列差がともにK以下のセルを全て覆う。盤全体を覆う最少台数と配置を、盤面を展開せずに求める。

## API

`ChebyshevSensorTiling(h,w,k)`。`count(),rows(),cols(),center(i,j)` で台数・分割行列数・位置を調べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChebyshevSensorTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ChebyshevSensorTiling p(7,5,1); assert(p.count()==6 && p.center(2,1)==(Cell{6,4}));
}
~~~
{% endraw %}

## 正当性

各軸を長さ2K+1以下の部分に分け、その直積の中央に一台ずつ置く。各部分の左上点同士はチェビシェフ距離2K+1以上なので、一つのセンサーが二つの左上点を覆うことはなく、台数の下界とも一致する。

## 計算量・制約

構築・台数取得・1台の座標取得はすべて時間・空間 $O(1)$。
