---
title: 一次元格子の連続点列の押し操作で目標点との共通数最大化
documentation_of: ../../daily/algorithm/LineSokobanTargets.hpp
---

## 問題

プレイヤーが原点にいて、箱と目標の印が整数座標に置かれている。隣の箱を連続する箱ごと1歩押せるが引けないとき、同時に印へ合わせられる最大個数を求める。

## API

`line_sokoban_targets(boxes,targets)` は印と箱の最大一致数を返す。

箱同士・印同士の座標はそれぞれ相異なる非零の int32_t。箱を押したあと原点へ戻れるので、左右は独立に考えられる。全箱を指定場所へ運ぶ場合は最大一致数と箱数を比較する。

## 計算量

$N,M$ は箱数と印数。 時間 $O((N+M)\log(N+M+1))$、領域 $O(N+M)$。

## なぜ正しいか

原点の一方を距離順に見る。動いた箱は手前から連続して詰まったブロックになり、残りは初期位置のまま。ある印をブロックの右端にするなら、そこまでにある箱数を幅とする区間の印、およびその先で既に合う箱を数えられる。右端候補と動かさない場合を比較する。[CF 1494C](https://codeforces.com/problemset/problem/1494/C)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineSokobanTargets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> box{-1,1,5,11,15}, mark{-4,-3,-2,6,7,15};
    assert(line_sokoban_targets(box,mark)==4);
}
~~~
{% endraw %}
