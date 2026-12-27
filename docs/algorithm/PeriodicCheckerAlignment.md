---
title: 周期的な市松模様を平行移動して色指定を最多に満たす
documentation_of: ../../daily/algorithm/PeriodicCheckerAlignment.hpp
---

整数格子上の点とその希望色、ブロック辺長 $K$ に対し、$K\times K$ ブロックの市松模様をずらして、合致する点を最大にする。

## API

`periodic_checker_alignment(k,wishes)`（名前空間 `eez::daily::board`）

`CheckerWish{row,col,black}` は負座標・重複を許す。返値の `(row,col)` は黒い正方形の左上で、両軸周期 $2K$。`matched` は満たす指定の個数。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicCheckerAlignment.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    std::vector<CheckerWish> p{{0,1,false},{1,2,false},{5,3,true},{5,4,true}}; assert(periodic_checker_alignment(3,p).matched==4);
}
~~~
{% endraw %}

## 判定の根拠

白希望を一軸 $K$ ずらして黒希望に直す。周期領域へ折り返し、各位相の黒正方形二枚の和を二次元累積和で得る。半周期ずらした反対色も候補に含まれる。

## 計算量と契約

時間 $O(N+K^2)$、領域 $O(K^2)$。実装の添字上限 $K\le11584$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
