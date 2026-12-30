---
title: 三次元格子の点削除と軸平行の全長直線の個数
documentation_of: ../../daily/algorithm/CarvedCubeLines.hpp
---

一辺 N の立方体から単位立方体を順に取り除く。各手の後、長さ N の直線状の棒を入れられる軸平行の位置の数を求める。

## API

`CarvedCubeLines(n)`、`erase(x,y,z)`。N は2以上。既に空のマスを消しても状態は変わらない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CarvedCubeLines.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    CarvedCubeLines b(2); assert(b.erase(0,0,0)==0 && b.erase(1,0,0)==1);
}
~~~
{% endraw %}

## 正当性

消去点を含む各軸の直線は1本ずつ。その累積消去数が初めて N となるときだけ答えを増やす。

## 計算量・制約

$Q$ 回の削除で時間 $O(Q\log Q)$、空間 $O(Q)$。
