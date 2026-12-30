---
title: 周期強制移動と任意単位移動で指定座標へ至る最少時刻
documentation_of: ../../daily/algorithm/WindAssistedVoyage.hpp
---

## 問題

周期的な四方の風が毎日船を1マス運ぶ。さらに自力で1マス進むか停止できるとき、出発点から指定座標への最少日数を求める。

## API

`wind_assisted_voyage(sx,sy,tx,ty,wind)` は最少日数、到達不能なら `nullopt`を返す。

風は文字 U,D,L,R の非空周期で長さ100万以下。風を打ち消してその場に留まれる。

## 計算量

N は風の周期、D は初期距離。 時間 $O(N+\log(N(D+1)+2))$、領域 $O(N)$。

## なぜ正しいか

t 日後の可能な位置は風だけの位置を中心とした半径 t のマンハッタン球。初期距離 D に対し D+1 周期後には、周期の純移動が周期長より短ければ到達可能、同じなら以降の周期末の可否は変化しない。単調性で最初の日を探せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WindAssistedVoyage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(wind_assisted_voyage(0,0,4,0,"R")==2);
}
~~~
{% endraw %}
